/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Sistemas Operativos 2026/2027
  *
  * @file class.h
  * @author Jonay Déniz Hernández  alu0101791623@ull.edu.es
  * @date Nov 21 2026
  * @brief Declaración de structs y métodos relacionados con los mismos.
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

#ifndef CLASS_H
#define CLASS_H

#include <string>
#include <vector>
#include <optional>
#include <expected>
#include <atomic>

struct Options {

  enum class CompressionType {

    NONE,
    GZIP,
    BZIP2,
    XZ,
    DECOMPRESS
  };

  CompressionType compression = CompressionType::NONE;
  std::vector<std::string> src_paths;
  std::string dest_path;
};

enum class ParseArgsError {

  unknown_option,
  multiple_compression_options,
  missing_arguments,
  extra_args,
};

// Este struct es del tema 3, el resto es del tema 2
struct CopyProgress {

  std::string src_path;
  std::string dest_path;
  std::uintmax_t total_bytes;
  std::atomic<std::uintmax_t> copied_bytes = 0;
};

std::string get_compression_command(Options::CompressionType compression);
std::optional<std::string> find_command(std::string_view command);
std::optional<std::string> get_enviroment_variable(const std::string& name);
std::string get_compression_extension(Options::CompressionType compression);
std::expected<Options, ParseArgsError> parse_arguments(int argc, char* argv[]);

std::string get_decompression_command(const std::string& source_path);

#endif