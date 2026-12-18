/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Sistemas Operativos 2026/2027
  *
  * @file threads.cc
  * @author Jonay Déniz Hernández  alu0101791623@ull.edu.es
  * @date Nov 29 2026
  * @brief Definición de las funciones de los hilos usados en main.
  * @bug There are no known bugs
  * @see https://campusvirtual.ull.es/2627/ingenieriaytecnologia/pluginfile.php/9516/mod_resource/content/22/practica-cpp.pdf
  * 
  * This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License 
  * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
  *
  * This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of 
  * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
  *
  * You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>. 
  */

#include <vector>
#include <stop_token>
#include <iostream>
#include <signal.h>
#include <expected>
#include <system_error>

#include "threads.h"
#include "funciones.h"

/**
  * @brief Función que espera a unas ciertas señales para hacer unas ciertas acciones con ellas (hilo de señales).
  * 
  * @param stop_token Indica al hilo de señales cuando terminar.
  * @param signal_set Señales a vigilar.
  * @param copy_stop Solicita la cancelación de la copia.
  * @param progress Contiene la información del progreso de cada archivo.
  */

void wait_for_signals(std::stop_token stop_token, sigset_t signal_set, std::stop_source copy_stop, const std::vector<CopyProgress>& progress) {

  while (!stop_token.stop_requested()) {

    siginfo_t signal_info;
    timespec timeout{.tv_sec = 0, .tv_nsec = 100'000'000};

    int signo = sigtimedwait(&signal_set, &signal_info, &timeout);

    if (signo == -1) {

      if (errno == EAGAIN || errno == EINTR) {

        continue;
      }

      auto aux = system_error_from_errno(std::format("Error al esperar las señales."));
      std::cerr << aux.error().what() << std::endl;
      return;
    }

    if ((signo == SIGINT) || (signo == SIGTERM)) {

      copy_stop.request_stop();
    }

    if (signo == SIGUSR1) {

      for (size_t i{}; i < progress.size(); i++) {

        if (progress[i].total_bytes == 0) {

          std::string message = std::format("Source: '{}' Bytes copied: '{}' Total size: '{}' Percentage: N/A", progress[i].src_path, progress[i].copied_bytes.load(), progress[i].total_bytes);
          std::cout << message << std::endl;

        } else {

          std::string message = std::format("Source: '{}' Bytes copied: '{}' Total size: '{}' Percentage: '{}'", progress[i].src_path, progress[i].copied_bytes.load(), progress[i].total_bytes, static_cast<double>(progress[i].copied_bytes) / static_cast<double>(progress[i].total_bytes) * 100);
          std::cout << message << std::endl;
        }
      }
    }
  }  
}

/**
  * @brief Función que recorre cada archivo para copiarlo según las opciones elegidas (hilo de copia).
  * 
  * @param options Opciones.
  * @param progress Progreso de cada archivo.
  * @param failed Indica si la copia ha fallado o no.
  * @param stop_token Permite detectar si se ha solicitado la cancelación de la copia.
  */

void copy_worker(const Options& options, std::vector<CopyProgress>& progress, bool& failed, std::stop_token stop_token) {

  try {
    for (size_t i{}; i < options.src_paths.size(); i++) {

      std::expected<void,std::system_error> result{};

      if (get_compression_command(options.compression) == "none") {

        result = copy_file(progress[i].src_path, progress[i].dest_path, progress[i], stop_token);
      } else if (get_compression_command(options.compression) == "decompress") {

        std::string command = get_decompression_command(progress[i].src_path);

        if (command.empty()) {

          failed = true;
          std::cerr << "copy: Formato de compresión no reconocido:" << progress[i].src_path << std::endl;
          continue;
        }

        std::optional<std::string> decompression_path = find_command(command);

        result = copy_file_decompressed(progress[i].src_path, progress[i].dest_path, decompression_path.value(), progress[i], stop_token);
      } else {
        
        auto command = get_compression_command(options.compression);
        std::optional<std::string> compression_path = find_command(command);
        
        result = copy_file_compressed(progress[i].src_path, progress[i].dest_path, compression_path.value(), progress[i], stop_token);
      }

      if (!result.has_value()) {

        if (result.error().code().value() == ECANCELED) {

          failed = true;
          std::cerr << "copy: " << result.error().what() << std::endl;
          break;
        } else {

          failed = true;
          std::cerr << "copy: " << result.error().what() << std::endl;
          continue;
        }      
      }
    }
  }

  catch (const std::system_error& e) {

    failed = true;
    std::cerr << std::format("copy: error inesperado ({}): {}", e.code().value(), e.what()) << std::endl;
  }

  catch (const std::exception& e) {

    failed = true;
    std::cerr << std::format("copy: error inesperado: {}", e.what()) << std::endl;
  }
}