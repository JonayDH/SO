/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Sistemas Operativos 2026/2027
  *
  * @file funciones.h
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

#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <filesystem>
#include <system_error>
#include <format>
#include <sys/types.h>
#include <string>
#include <expected>

#include <stop_token>

#include "class.h"
#include "copyprogress.h"

// Tema 1
bool is_directory(const std::string& path);
bool is_same_file(const std::string& source_path, const std:: string& destination_path);
std::expected<void, std::system_error> copy_file(const std::string& source_path, const std::string& destination_path, CopyProgress& progress, std::stop_token stop_token ,mode_t dst_perms = 0644);
std::unexpected<std::system_error> system_error_from_errno(const std::string& context);

// Tema 2
void print_usage();
std::expected<void, std::system_error> copy_file_compressed(const std::string& source_path, const std::string& destination_path, const std::string& compression_path, CopyProgress& progress, std::stop_token stop_token, mode_t dst_perms = 0644);

// Tema 3
std::string make_dest_path(const std::string& src_path, const Options& options);
std::uintmax_t get_file_size(const std::string& src_path);
std::expected<sigset_t, std::system_error> block_signals();
void wait_for_signals(std::stop_token stop_token, sigset_t signal_set, std::stop_source copy_stop, const std::vector<CopyProgress>& progress);
void copy_worker(const Options& options, std::vector<CopyProgress>& progress, bool& failed, std::stop_token stop_token);

#endif