#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <sys/types.h>
#include <filesystem>
#include <string>
#include <expected>

bool ComprobarArgumentos(int argc, char* argv[]);
bool EsDirectorio(const std::string& ruta);
bool EsMismoArchivo(const std::string& origen_ruta, const std:: string& destino_ruta);
std::expected<void, std::system_error> copy_file(const std::string& src_path, const std::string& dest_path, mode_t dst_perms = 0644);

#endif