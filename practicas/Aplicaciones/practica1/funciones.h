/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Sistemas Operativos 2026/2027
  *
  * @file funciones.h
  * @author Jonay Déniz Hernández  alu0101791623@ull.edu.es
  * @date Nov 14 2026
  * @brief Funciones necesarias para el main.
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

#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <filesystem>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <vector>
#include <system_error>
#include <format>
#include <sys/types.h>
#include <string>
#include <expected>
#include <cerrno>

std::unexpected<std::system_error> system_error_from_errno(const std::string& context);
bool check_argcs(int argc, char* argv[]);
bool is_directory(const std::string& path);
bool is_same_file(const std::string& source_path, const std:: string& destination_path);
//std::expected<void, std::system_error> copy_file_compressed(const std::string& source_path, const std::string& destination_path, const std::string& compression_path, mode_t dst_perms = 0644);
std::expected<void, std::system_error> copy_file(const std::string& source_path, const std::string& destination_path, mode_t dst_perms = 0644);

std::expected<void, std::system_error> copy_file_compressed(const std::string& source_path, const std::string& destination_path, const std::string& compression_path, mode_t dst_perms) {

  int source_descriptor = open(source_path.c_str(), O_RDONLY);

  if (source_descriptor == -1) {

    return system_error_from_errno(std::format("Error al abrir el fichero '{}'", source_path));
  }

  int pipefd[2];

  int result = pipe(pipefd);

  if (result == -1) {

    close(source_descriptor);    

    return system_error_from_errno("No se pudo crear la tubería.");
  }

  pid_t pid = fork();

  if (pid == -1 ) {

    close(pipefd[0]);
    close(pipefd[1]);
    close(source_descriptor);

    return system_error_from_errno("Error al crear un proceso hijo.");
  } else if (pid == 0) {

    // Aqui va lo del hijo
    close(pipefd[1]);
    close(source_descriptor);

    int aux{};

    aux = dup2(pipefd[0], STDIN_FILENO);

    if (aux == -1) {

      _exit(125);
    }

    close(pipefd[0]);

    int destination_descriptor = open(destination_path.c_str(), O_WRONLY | O_TRUNC | O_CREAT, dst_perms);

    if (destination_descriptor == -1) {

      _exit(125);
    }

    aux = dup2(destination_descriptor, STDOUT_FILENO);

    if (aux == -1) {

      close(destination_descriptor);
      _exit(125);
    }
    close(destination_descriptor);

    sigset_t empty_mask;
    int result = sigemptyset(&empty_mask);

    if (result == -1) {

      _exit(125);
    }

    result = sigprocmask(SIG_SETMASK, &empty_mask, nullptr);

    if (result == -1) {

      _exit(125);
    }  

    char* args[] = {const_cast<char*>(compression_path.c_str()),nullptr};
    execv(compression_path.c_str(), args);
    
    int error = errno;

    if (error == EACCES || error == ENOEXEC) {

      _exit(126);
    } else if (error == ENOENT) {

      _exit(127);
    }

    _exit(EXIT_FAILURE);

  } else {

    // Aqui va lo del padre
    close(pipefd[0]);

    std::vector<uint8_t> buffer;

    size_t bytes_needed_read{131072};
    size_t total_bytes_read{};
    ssize_t bytes_read{};

    size_t bytes_needed_write{};
    size_t total_bytes_written{};
    ssize_t bytes_written{};

    while (true) {

      while (total_bytes_read < bytes_needed_read) {

        buffer.resize(bytes_needed_read);
      
        bytes_read = read(source_descriptor,buffer.data() + total_bytes_read,bytes_needed_read - total_bytes_read);

        if (bytes_read == -1) {

          auto aux = system_error_from_errno(std::format("Error al leer en el fichero '{}'", source_path));

          close (pipefd[1]);
          close (source_descriptor);
          int status;
          waitpid(pid, &status, 0);

          return aux;
      } else if (bytes_read == 0) {

        break; // Fin del fichero
      }

        total_bytes_read += static_cast<size_t>(bytes_read);
      }

      buffer.resize(total_bytes_read);
      bytes_needed_write = total_bytes_read;

      while (total_bytes_written < bytes_needed_write) {

        bytes_written = write(pipefd[1], buffer.data() + total_bytes_written, bytes_needed_write - total_bytes_written);

        if (bytes_written == -1) {

          auto aux = system_error_from_errno(std::format("Error al escribir en la tubería '{}'", pipefd[1]));

          close (pipefd[1]);
          close (source_descriptor);
          int status;
          waitpid(pid, &status, 0);

          return aux;
        }

        total_bytes_written += static_cast<size_t>(bytes_written);
      }

      if (bytes_read == 0) {

        close (pipefd[1]);
        close (source_descriptor);
        break;
      }

      bytes_needed_write = 0;
      total_bytes_written = 0;
      bytes_written = 0;

      bytes_read = 0;
      total_bytes_read = 0;
      buffer.clear();

    }

    int status;
    int waitpid_result = waitpid(pid, &status, 0);

    if (waitpid_result == -1) {

      return system_error_from_errno("No se ha podido esperar al proceso.");
    }

    if (WIFEXITED(status)) {

      int exit_code = WEXITSTATUS(status);

      if (exit_code == 0) {

        return {};
      } else if (exit_code == 126) {

        return std::unexpected(std::system_error(EACCES,std::system_category(),std::format("No se pudo ejecutar el comando '{}'", compression_path)));
      } else if (exit_code == 127) {

        return std::unexpected(std::system_error(ENOENT,std::system_category(),std::format("No se encontró el comando '{}'", compression_path)));
      } else {

        return std::unexpected(std::system_error(EIO,std::system_category(),std::format("El comando '{}' terminó con el código '{}'", compression_path, exit_code)));
      }
    } else if (WIFSIGNALED(status)) {
    
      int signal = WTERMSIG(status);

      return std::unexpected(std::system_error(EIO,std::system_category(),std::format("El comando '{}' terminó por la señal '{}'", compression_path, signal)));
    }

    return std::unexpected(std::system_error(EIO,std::system_category(),std::format("Error desconocido")));
  }
}

#endif