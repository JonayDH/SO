#include <sys/stat.h>
#include <string>
#include <filesystem>
#include <expected>
#include <system_error>
#include <fcntl.h>
#include <format>
#include <vector>
#include <unistd.h>

#include "funciones.h"

bool isdirectory(const std::string& path) {

  struct stat st;

  if (stat(path.c_str(), &st) == -1) {

    return false;
  } else {

    if (S_ISDIR(st.st_mode)) {

      return true;
    } else {

      return false;
    }
  }
}

std::string getfilename(const std::string& path) {

  std::filesystem::path origen = path;

  return origen.filename().string();
}

std::unexpected<std::system_error> system_error_from_errno(std::string context) {

  return std::unexpected(std::system_error(errno, std::system_category(), std::move(context)));
}

std::expected<std::string, std::system_error> copyscript(const std::string& file_path, const std::string& directory_path, mode_t dst_perms) {

  std::string dest_path = directory_path + "/" + getfilename(file_path) + ".last";

  int source_descriptor = open (file_path.c_str(), O_RDONLY);

  if (source_descriptor == -1) {

    return system_error_from_errno(std::format("No se ha podido abrir el fichero {}", file_path));
  }

  int destination_file_descriptor = open(dest_path.c_str(), O_WRONLY | O_TRUNC | O_CREAT, dst_perms);

  if (destination_file_descriptor == -1) {

    auto aux = system_error_from_errno(std::format("No se ha podido abrir el fichero {}", dest_path));

    close (source_descriptor);

    return aux;
  }

  std::string first_line{};
  bool is_first_line{true};

  std::vector<uint8_t> buffer;

  size_t bytes_needed_read{512};
  ssize_t bytes_read{};
  size_t total_read{};

  size_t bytes_needed_write{};
  ssize_t bytes_writen{};
  size_t total_write{};

  while (true) {

    buffer.resize(bytes_needed_read);

    while (total_read < bytes_needed_read) {

      bytes_read = read(source_descriptor, buffer.data() + total_read, bytes_needed_read - total_read);

      if (bytes_read == -1) {

        auto aux = system_error_from_errno("Error al leer el fichero");

        close(destination_file_descriptor);
        close(source_descriptor);

        return aux;
      } else if (bytes_read == 0) {

        break;
      }

      total_read += static_cast<size_t>(bytes_read);
    }

    buffer.resize(total_read);

    if (is_first_line) {

      for (size_t i{}; i < buffer.size(); i++) {

        if (buffer[i] == '\n') {

          is_first_line = false;
          break;
        } else {

          first_line.push_back(buffer[i]);
        }
      }
    }

    bytes_needed_write = total_read;

    while (total_write < bytes_needed_write) {

      bytes_writen = write(destination_file_descriptor, buffer.data() + total_write, bytes_needed_write - total_write);

      if (bytes_writen == -1) {

        auto aux = system_error_from_errno("Error al escribir el fichero");
        
        close(destination_file_descriptor);
        close(source_descriptor);

        return aux;
      } else if (bytes_writen == 0) {

        break;
      }

      total_write += static_cast<size_t>(bytes_writen);
    }

    if (bytes_read == 0) {

      break;
    }

    bytes_writen = 0;
    bytes_needed_write = 0;
    total_write = 0;

    total_read = 0;
    bytes_read = 0;
    buffer.clear();
  }

  close(source_descriptor);
  close(destination_file_descriptor);

  return first_line;
}