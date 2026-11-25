/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Sistemas Operativos 2026/2027
  *
  * @file copy.cc
  * @author Jonay Déniz Hernández  alu0101791623@ull.edu.es
  * @date Nov 22 2026
  * @brief Programa que copia un archivo (replica el comportamiento del comando cp)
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

#include <filesystem>
#include <system_error>
#include <format>
#include <sys/types.h>
#include <string>
#include <expected>
#include <signal.h>
#include <iostream>
#include <thread>

#include "funciones.h"
#include "copyprogress.h"

int protected_main(int argc, char* argv[]) {

  sigset_t sigpipe_set;

  sigemptyset(&sigpipe_set);
  sigaddset(&sigpipe_set, SIGPIPE);

  if (sigprocmask(SIG_BLOCK, &sigpipe_set, nullptr) == -1) {

    std::cerr << "copy: Error al bloquear la señal SIGPIPE." << std::endl;
    return EXIT_FAILURE;
  }

  auto arguments_result = parse_arguments(argc, argv);

  if (!arguments_result.has_value()) {

    switch (arguments_result.error()) {

      case ParseArgsError::unknown_option:

        std::cerr << "copy: Opción desconocida." << std::endl;
        break;

      case ParseArgsError::multiple_compression_options:

        std::cerr << "copy: Solo se admite una opción de compresión." << std::endl;
        break;

      case ParseArgsError::missing_arguments:

        std::cerr << "copy: Faltan argumentos." << std::endl;
        break;
    }

    print_usage();
    return EXIT_FAILURE;
  }

  Options options = arguments_result.value();

  std::optional<std::string> compression_path{};

  if (options.compression != Options::CompressionType::NONE) {

    auto command = get_compression_command(options.compression);
    compression_path = find_command(command);

    if (!compression_path.has_value()) {

      std::cerr << std::format("copy: '{}' no está instalado.", command) << std::endl;
      return EXIT_FAILURE;
    }
  }

  if ((options.src_paths.size() > 1) && !(is_directory(options.dest_path))) {

    std::cerr << "copy: DESTINO debe ser un directorio." << std::endl;
    return EXIT_FAILURE;
  }

  std::vector<CopyProgress> progress(options.src_paths.size());
  int count{};

  for (std::string src_path : options.src_paths) {

    std::string dest_path = make_dest_path(src_path, options);

    if (is_same_file(src_path, dest_path)) {

      std::cerr << std::format("'{}' y '{}' son el mismo archivo.", src_path, dest_path) << std::endl;
      return EXIT_FAILURE;
    }

    progress[count].src_path = src_path;
    progress[count].dest_path = dest_path;
    progress[count].total_bytes = get_file_size(src_path);

    count++;
  }

  bool copy_failed{false};

  std::jthread signal_thread(wait_for_signals(), signal_set, copy_stop, std::cref(progress));
  
  {
    std::jthread copy_thread(copy_worker, std::cref(options), std::ref(progress), std::ref(copy_failed), copy_stop.get_token());
  }

  // if (is_directory(destination)) {

  //   std::filesystem::path source_aux{source};
  //   std::filesystem::path destination_aux{destination};
    
  //   destination_aux = destination_aux / source_aux.filename();

  //   destination = destination_aux.string();
  // }

  // destination += get_compression_extension(options.compression);

  // if (is_same_file(source, destination)) {

  //   std::cerr << "copy: ORIGEN y DESTINO son el mismo archivo." << std::endl;
  //   return EXIT_FAILURE;
  // }

  // std::expected<void,std::system_error> result{};

  // if (options.compression != Options::CompressionType::NONE) {

  //   result = copy_file_compressed(source, destination, compression_path.value());
  // } else {

  //   result = copy_file(source, destination);
  // }

  // if (!result.has_value()) {

  //   std::cerr << "copy: " << result.error().what() << std::endl;
  //   return EXIT_FAILURE;
  // }

  // return EXIT_SUCCESS;
}

int main(int argc, char* argv[]) {

  try {

    return protected_main(argc, argv);
  }

  catch (const std::system_error& e) {

    std::cerr << std::format("copy: error inesperado ({}): {}", e.code().value(), e.what()) << std::endl;
  }

  catch (const std::exception& e) {

    std::cerr << std::format("copy: error inesperado: {}", e.what()) << std::endl;
  }

  return EXIT_FAILURE;
}