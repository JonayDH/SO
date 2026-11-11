#include "funciones.h"

#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <unistd.h>
#include <vector>
#include <system_error>

#include <iostream> // Borrar después de las pruebas

bool ComprobarArgumentos(int argc, char* argv[]) {

  if (argc != 3) {

    return false;
  }

  return true;
}

bool EsDirectorio(const std::string& ruta) {

  struct stat st;

  if (stat(ruta.c_str(), &st) == -1) {

    return false;

  } else {

    if (!S_ISDIR(st.st_mode)) {

      return false;
    }
  }

  return true;
}

bool EsMismoArchivo(const std::string& origen_ruta, const std:: string& destino_ruta) {

  struct stat st_origen;
  struct stat st_destino;

  if (stat(origen_ruta.c_str(), &st_origen) == -1 || stat(destino_ruta.c_str(), &st_destino) == -1) {

    return false;

  } else {

    if ((st_origen.st_dev == st_destino.st_dev) && (st_origen.st_ino == st_destino.st_ino)) {

      return true;
    }
  }

  return false;
}

std::expected<void, std::system_error> copy_file(const std::string& src_path, const std::string& dest_path, mode_t dst_perms) {

  int source_descriptor = open(src_path.c_str(), O_RDONLY);

  if (source_descriptor == -1) {

    return std::unexpected(std::system_error(errno, std::system_category(),"Error al leer el fichero"));
  }

  int destiny_descriptor = open(dest_path.c_str(), O_WRONLY | O_TRUNC);

  if (destiny_descriptor == -1) {

    destiny_descriptor = open(dest_path.c_str(), O_WRONLY | O_CREAT, dst_perms);
  }

  std::vector<uint8_t> buffer;
  size_t bytes_necesarios{131072};
  ssize_t bytes_leidos{};
  size_t total_leidos{};


  size_t bytes_needed_write{};
  size_t total_bytes_write{};
  ssize_t bytes_write{};

  while (true) {

    while (total_leidos < bytes_necesarios) {

      buffer.resize(bytes_necesarios);
    
      bytes_leidos = read(source_descriptor,buffer.data() + total_leidos,bytes_necesarios - total_leidos);

      if (bytes_leidos == -1) {

        close(source_descriptor);
        close(destiny_descriptor);
        return std::unexpected(std::system_error(errno, std::system_category(),"Error al leer el fichero"));
      } else if (bytes_leidos == 0) {

        break; // Fin del fichero
      }

      total_leidos += static_cast<size_t>(bytes_leidos);
    }

    buffer.resize(total_leidos);
    bytes_needed_write = total_leidos;

    while (total_bytes_write < bytes_needed_write) {

      bytes_write = write(destiny_descriptor,buffer.data() + total_bytes_write,bytes_needed_write - total_bytes_write);

      if (bytes_write == -1) {

        close(source_descriptor);
        close(destiny_descriptor);
        return std::unexpected(std::system_error(errno, std::system_category(),"Error al leer el fichero"));
      }

      total_bytes_write += static_cast<size_t>(bytes_write);
    }

    if (bytes_leidos == 0) {

      break; // Fin del archivo
    }

    bytes_needed_write = 0;
    total_bytes_write = 0;
    bytes_write = 0;


    bytes_leidos = 0;
    total_leidos = 0;
    buffer.clear();
  }

  close(source_descriptor);
  close(destiny_descriptor);

  return {};
}