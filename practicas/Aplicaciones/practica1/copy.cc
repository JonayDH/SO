#include <iostream>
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

// Esta función ya está completada
std::unexpected<std::system_error> system_error_from_errno(std::string context) {

  return std::unexpected(std::system_error(errno, std::system_category(), std::move(context)));
}

// Esta función ya está completada.
bool check_argcs(int argc, char* argv[]) {

  if (argc != 3) {

    return false;
  }

  return true;
}

// Esta función ya está completada.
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

// Esta función ya está completada.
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

std::expected<void, std::system_error> copy_file(const std::string& source_path, const std::string& destination_path, mode_t dst_perms = 0644) {

  int source_descriptor = open(source_path.c_str(), O_RDONLY);

  if (source_descriptor == -1) {

    return system_error_from_errno(std::format("Error al abrir el fichero '{}'", source_path));
  }

  int destination_descriptor = open(destination_path.c_str(), O_WRONLY | O_TRUNC);

  if (destination_descriptor == -1) {

    destination_descriptor = open(destination_path.c_str(), O_WRONLY | O_CREAT, dst_perms);

    if (destination_descriptor == -1) {

      return system_error_from_errno(std::format("Error al abrir el fichero '{}'", destination_path));
    }
  }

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

        return system_error_from_errno(std::format("Error al leer en el fichero '{}'", source_path));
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

        return system_error_from_errno(std::format("Error al escribir en el fichero '{}'", destination_path));
      }

      if (bytes_written == 0) {

        break;
      }

      total_bytes_written += static_cast<size_t>(bytes_written);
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

  if (close(source_descriptor) == -1) {

    return system_error_from_errno(std::format("Error al cerrar el fichero '{}'", source_path));
  }
  
  if (close(destination_descriptor) == -1) {

    return system_error_from_errno(std::format("Error al cerrar el fichero '{}'", destination_path));
  }

  return {};
}

int main(int argc, char* argv[]) {

  if (!check_argcs(argc,argv)) {

    std::cerr << "copy: se deben indicar los archivos SOURCE y DESTINO." << std::endl;
    return 1;
  }

  std::string source{argv[1]};
  std::string destination{argv[2]};

  if (is_directory(destination)) {

    std::filesystem::path source_aux{source};
    std::filesystem::path destination_aux{destination};
    
    destination_aux = destination_aux / source_aux.filename();

    destination = destination_aux.string();
  }

  if (is_same_file(source, destination)) {

    std::cerr << "copy: SOURCE y DESTINO son el mismo archivo." << std::endl;
    return 1;
  }

  auto result = copy_file(source, destination);

  if (!result.has_value()) {

    std::cerr << "copy: " << result.error().what() << std::endl;
    return 1;
  }

  return 0;
}