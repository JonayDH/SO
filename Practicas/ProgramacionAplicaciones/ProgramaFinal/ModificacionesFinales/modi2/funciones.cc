/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Sistemas Operativos 2026/2027
  *
  * @file funciones.cc
  * @author Jonay Déniz Hernández  alu0101791623@ull.edu.es
  * @date Nov 22 2026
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
#include <sys/wait.h>
#include <iostream>

#include "funciones.h"
#include "class.h"

// Tema 1

/**
  * @brief Función que obtiene el error del sistema mediante errno.
  * 
  * @param context Contexto del error del sistema.
  * 
  * @return Error del sistema.
  */

std::unexpected<std::system_error> system_error_from_errno(const std::string& context) {

  return std::unexpected(std::system_error(errno, std::system_category(), std::move(context)));
}

/**
  * @brief Función que comprueba si una ruta es un directorio o no.
  * 
  * @param path Ruta a comprobar.
  * 
  * @return True si es directorio, false si no.
  */

bool is_directory(const std::string& path) {

  struct stat st;

  if (stat(path.c_str(), &st) == -1) {

    return false;

  } else {

    if (!S_ISDIR(st.st_mode)) {

      return false;
    }
  }

  return true;
}

/**
  * @brief Función que comprueba si dos rutas son el mismo fichero.
  * 
  * @param source_path Ruta 1.
  * @param destination_path Ruta 2.
  * 
  * @return True si son el mismo fichero, false si no.
  */

bool is_same_file(const std::string& source_path, const std:: string& destination_path) {

  struct stat st_source;
  struct stat st_destination;

  if (stat(source_path.c_str(), &st_source) == -1 || stat(destination_path.c_str(), &st_destination) == -1) {

    return false;

  } else {

    if ((st_source.st_dev == st_destination.st_dev) && (st_source.st_ino == st_destination.st_ino)) {

      return true;
    }
  }

  return false;
}

/**
  * @brief Función que copia un fichero en otro fichero.
  * 
  * @param source_path Ruta del fichero a copiar.
  * @param destination_path Ruta del fichero en donde dejar la copia.
  * @param dst_perms Permisos que tendrá el fichero donde se dejará la copia.
  * @param progress Progreso de la copia para cada fichero.
  * @param stop_stoken Token de parada.
  * 
  * @return void si no hubo ningún error, system_error si algo salio mal.
  */

std::expected<void, std::system_error> copy_file(const std::string& source_path, const std::string& destination_path, CopyProgress& progress, std::stop_token stop_token , mode_t dst_perms) {

  int source_descriptor = open(source_path.c_str(), O_RDONLY);

  if (source_descriptor == -1) {

    return system_error_from_errno(std::format("Error al abrir el fichero '{}'", source_path));
  }

  int destination_descriptor = open(destination_path.c_str(), O_WRONLY | O_TRUNC | O_CREAT, dst_perms);

  if (destination_descriptor == -1) {

    auto aux = system_error_from_errno(std::format("Error al abrir el fichero '{}'", destination_path));

    close (source_descriptor);

    return aux;
  }

  std::vector<uint8_t> buffer;

  size_t bytes_needed_read{131072};
  size_t total_bytes_read{};
  ssize_t bytes_read{};

  size_t bytes_needed_write{};
  size_t total_bytes_written{};
  ssize_t bytes_written{};

  while (true) {

    if (stop_token.stop_requested()) {

      close (source_descriptor);
      close (destination_descriptor);
      unlink(destination_path.c_str());

      return std::unexpected(std::system_error(ECANCELED, std::system_category(), std::format("Se ha cancelado la copia.")));
    }

    while (total_bytes_read < bytes_needed_read) {

      buffer.resize(bytes_needed_read);
    
      bytes_read = read(source_descriptor,buffer.data() + total_bytes_read,bytes_needed_read - total_bytes_read);

      if (bytes_read == -1) {

        auto aux = system_error_from_errno(std::format("Error al leer en el fichero '{}'", source_path));

        close (source_descriptor);
        close (destination_descriptor);

        return aux;
      } else if (bytes_read == 0) {

        break; // Fin del fichero
      }

      total_bytes_read += static_cast<size_t>(bytes_read);
    }

    buffer.resize(total_bytes_read);
    bytes_needed_write = total_bytes_read;

    while (total_bytes_written < bytes_needed_write) {

      bytes_written = write(destination_descriptor,buffer.data() + total_bytes_written,bytes_needed_write - total_bytes_written);

      if (bytes_written == -1) {

        auto aux = system_error_from_errno(std::format("Error al escribir en el fichero '{}'", destination_path));

        close (source_descriptor);
        close (destination_descriptor);

        return aux;
      }

      total_bytes_written += static_cast<size_t>(bytes_written);
      progress.copied_bytes += static_cast<size_t>(bytes_written);
    }

    if (bytes_read == 0) {

      break; // Fin del archivo
    }

    bytes_needed_write = 0;
    total_bytes_written = 0;
    bytes_written = 0;

    bytes_read = 0;
    total_bytes_read = 0;
    buffer.clear();
  }

  close(source_descriptor);
  close(destination_descriptor);

  return {};
}

// Tema 2

/// @brief Función que imprime el uso del programa.

void print_usage() {

  std::cerr << "uso: copy [[-d] | [-z | -j | -x]] ORIGEN DESTINO" << std::endl;
}

/**
  * @brief Función que copia un fichero en otro fichero de manera comprimida.
  * 
  * @param source_path Ruta del fichero a copiar.
  * @param destination_path Ruta del fichero en donde dejar la copia.
  * @param compression_path Ruta de donde se encuentra el método de compresión con el que comprimir.
  * @param dst_perms Permisos que tendrá el fichero donde se dejará la copia.
  * @param progress Progreso de la copia para cada fichero.
  * @param stop_stoken Token de parada.
  *  
  * @return void si no hubo ningún error, system_error si algo salio mal.
  */

std::expected<void, std::system_error> copy_file_compressed(const std::string& source_path, const std::string& destination_path, const std::string& compression_path, CopyProgress& progress, std::stop_token stop_token, mode_t dst_perms) {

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

    // Proceso hijo

    close(pipefd[1]);
    close(source_descriptor);

    int destination_descriptor{};

    if ((dup2(pipefd[0], STDIN_FILENO)) == -1) {

      _exit(125);
    }

    close(pipefd[0]);

    if((destination_descriptor = open(destination_path.c_str(), O_WRONLY | O_TRUNC | O_CREAT, dst_perms)) == -1) {

      _exit(125);
    }

    if((dup2(destination_descriptor, STDOUT_FILENO)) == -1) {

      close (destination_descriptor);
      _exit(125);
    }

    close(destination_descriptor);

    sigset_t empty_mask;
    if ((sigemptyset(&empty_mask)) == -1) {

      _exit(125);
    }

    if ((sigprocmask(SIG_SETMASK, &empty_mask, nullptr)) == -1) {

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

    // Proceso padre

    close(pipefd[0]);

    std::vector<uint8_t> buffer;

    size_t bytes_needed_read{131072};
    size_t total_bytes_read{};
    ssize_t bytes_read{};

    size_t bytes_needed_write{};
    size_t total_bytes_written{};
    ssize_t bytes_written{};

    while (true) {

      if (stop_token.stop_requested()) {

        close (pipefd[1]);
        close (source_descriptor);
        int status;
        waitpid(pid, &status, 0);
        unlink(destination_path.c_str());

        return std::unexpected(std::system_error(ECANCELED, std::system_category(), std::format("Se ha cancelado la copia.")));
      }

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
        progress.copied_bytes += static_cast<size_t>(bytes_written);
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

/**
  * @brief Método que construye la ruta de destino basandote en la origen y las opciones seleccionadas.
  * 
  * @param src_path Ruta origen.
  * @param options Opciones.
  * 
  * @return Ruta de destino. 
  */

std::string make_dest_path(const std::string& src_path, const Options& options) {

  if (is_directory(options.dest_path)) {

    std::filesystem::path source_aux{src_path};
    std::filesystem::path destination_aux{options.dest_path};

    destination_aux = destination_aux / source_aux.filename();

    std::string destination_aux_string{destination_aux.string()};

    destination_aux_string += get_compression_extension(options.compression);
    return destination_aux_string;
  } else {

    std::string aux = options.dest_path + get_compression_extension(options.compression);
    return aux;
  }
}

/**
  * @brief Función que devuelve el tamaño de un fichero.
  * 
  * @param src_path Ruta del fichero. 
  * 
  * @return Tamaño del fichero.
  */

std::uintmax_t get_file_size(const std::string& src_path) {

  struct stat st;

  if(stat(src_path.c_str(), &st) == -1) {
    
    return 0;
  } else {

    return st.st_size;
  }
}

/**
  * @brief Función que bloquea las señales necesarias
  * 
  * @return sigset_t con las señales o system_error si no se pudieron bloquear las señales
  */

std::expected<sigset_t, std::system_error> block_signals() {

  sigset_t signal_set;

  sigemptyset(&signal_set);
  sigaddset(&signal_set, SIGINT);
  sigaddset(&signal_set, SIGTERM);
  sigaddset(&signal_set, SIGUSR1);

  int error = pthread_sigmask(SIG_BLOCK, &signal_set, nullptr);

  if (error != 0) {

    return std::unexpected(std::system_error(error, std::system_category(), "No se pudieron bloquear las señales."));
  }
  
  return signal_set;
}

std::expected<void, std::system_error> copy_file_decompressed(const std::string& source_path, const std::string& destination_path, const std::string& compression_path, CopyProgress& progress, std::stop_token stop_token, mode_t dst_perms) {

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

    // Proceso hijo

    close(pipefd[1]);
    close(source_descriptor);

    int destination_descriptor{};

    if ((dup2(pipefd[0], STDIN_FILENO)) == -1) {

      _exit(125);
    }

    close(pipefd[0]);

    if((destination_descriptor = open(destination_path.c_str(), O_WRONLY | O_TRUNC | O_CREAT, dst_perms)) == -1) {

      _exit(125);
    }

    if((dup2(destination_descriptor, STDOUT_FILENO)) == -1) {

      close (destination_descriptor);
      _exit(125);
    }

    close(destination_descriptor);

    sigset_t empty_mask;
    if ((sigemptyset(&empty_mask)) == -1) {

      _exit(125);
    }

    if ((sigprocmask(SIG_SETMASK, &empty_mask, nullptr)) == -1) {

      _exit(125);
    }

    char* args[] = {const_cast<char*>(compression_path.c_str()),const_cast<char*>("-dc"),nullptr};
    execv(compression_path.c_str(), args);
    
    int error = errno;

    if (error == EACCES || error == ENOEXEC) {

      _exit(126);
    } else if (error == ENOENT) {

      _exit(127);
    }

    _exit(EXIT_FAILURE);

  } else { 

    // Proceso padre

    close(pipefd[0]);

    std::vector<uint8_t> buffer;

    size_t bytes_needed_read{131072};
    size_t total_bytes_read{};
    ssize_t bytes_read{};

    size_t bytes_needed_write{};
    size_t total_bytes_written{};
    ssize_t bytes_written{};

    while (true) {

      if (stop_token.stop_requested()) {

        close (pipefd[1]);
        close (source_descriptor);
        int status;
        waitpid(pid, &status, 0);
        unlink(destination_path.c_str());

        return std::unexpected(std::system_error(ECANCELED, std::system_category(), std::format("Se ha cancelado la copia.")));
      }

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
        progress.copied_bytes += static_cast<size_t>(bytes_written);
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