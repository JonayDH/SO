#include "funciones.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <filesystem>
#include <string>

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

std::expected<void, std::system_error> copy_file(const std::string& src_path, const std::string& dest_path, mode_t dst_perms = 0644) {
  
}