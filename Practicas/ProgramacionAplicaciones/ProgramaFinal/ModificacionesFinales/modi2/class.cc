/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Sistemas Operativos 2026/2027
  *
  * @file class.cc
  * @author Jonay Déniz Hernández  alu0101791623@ull.edu.es
  * @date Nov 21 2026
  * @brief Definición de métodos relacionados con la compresión.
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

#include <unistd.h>
#include <vector>
#include <string>
#include <expected>
#include <optional>

#include "class.h"

/**
  * @brief Función que obtiene el comando de comando según el tipo de compresión.
  * 
  * @param compression Tipo de compresión.
  * 
  * @return Comando de compresión.
  */

std::string get_compression_command(Options::CompressionType compression) {

  switch (compression) {

    case Options::CompressionType::GZIP:

      return "gzip";

    case Options::CompressionType::BZIP2:

      return "bzip2";

    case Options::CompressionType::XZ:

      return "xz";

    case Options::CompressionType::NONE:

      return "none";

    case Options::CompressionType::DECOMPRESS:

      return "decompress";

    default:

      return "none";
  }
}

/**
  * @brief Función que obtiene en donde se encuentra el comando de compresión.
  * 
  * @param command Nombre del comando.
  * 
  * @return Ruta del commando o null.
  */

std::optional<std::string> find_command(std::string_view command) {

  auto result = get_enviroment_variable ("PATH");

  if (result.has_value()) {

    std::string result_value = result.value();

    size_t pos_init{};
    size_t pos_separator{};

    while ((pos_separator = result_value.find(':', pos_init)) != std::string::npos) {

      std::string path_aux = result_value.substr(pos_init, pos_separator - pos_init);

      pos_init = pos_separator + 1;

      std::string new_path = path_aux + "/" + static_cast<std::string>(command);

      if (access(new_path.c_str(), X_OK) == 0) {
        
        return new_path;
      }
    }

    std::string path_aux = result_value.substr(pos_init);
    std::string new_path = path_aux + "/" + static_cast<std::string>(command);

    if (access(new_path.c_str(), X_OK) == 0) {
        
      return new_path;
    }

    return std::nullopt;

  } else {

    return std::nullopt;
  }
}

/**
  * @brief Función que obtiene el valor de una variable de entorno.
  * 
  * @param name Variable de entorno.
  * 
  * @return Valor de la variable de entorno.
  */

std::optional<std::string> get_enviroment_variable(const std::string& name) {

  char* value = getenv(name.c_str());

  if (value) {

    return std::string(value);
  } else {

    return std::nullopt;
  }
}

/**
  * @brief Función que devuelve el tipo de extensión de la compresión.
  * 
  * @param compression Tipo de compresión.
  * 
  * @return Extensión de la compresión.
  */

std::string get_compression_extension(Options::CompressionType compression) {

  switch (compression) {

    case Options::CompressionType::NONE:

      return "";
    
    case Options::CompressionType::BZIP2:

      return ".bz2";

    case Options::CompressionType::GZIP:

      return ".gz";

    case Options::CompressionType::XZ:

      return ".xz";

    default:

      return "";
  }
}

/**
  * @brief Función que comprueba los argumentos.
  * 
  * @param argc Número de argumentos.
  * @param argv Argumentos.
  * 
  * @return Opción de compresión o tipo de error. 
  */

std::expected<Options, ParseArgsError> parse_arguments(int argc, char* argv[]) {

  std::vector<std::string_view> args(argv + 1, argv + argc);
  Options options;

  bool compression_selected{false};

  for (auto it = args.begin(), end = args.end(); it != end; ++it) {

    if (*it == "-d") {

      if (compression_selected) {

        return std::unexpected(ParseArgsError::extra_args);
      }

      options.compression = Options::CompressionType::DECOMPRESS;
      compression_selected = true;
    } else if (*it == "-z") {

      if (compression_selected) {

        return std::unexpected(ParseArgsError::multiple_compression_options);
      }

      options.compression = Options::CompressionType::GZIP;
      compression_selected = true;
    } else if (*it == "-j") {

      if (compression_selected) {

        return std::unexpected(ParseArgsError::multiple_compression_options);
      }

      options.compression = Options::CompressionType::BZIP2;
      compression_selected = true;
    } else if (*it == "-x") {

      if (compression_selected) {

        return std::unexpected(ParseArgsError::multiple_compression_options);
      }

      options.compression = Options::CompressionType::XZ;
      compression_selected = true;
    } else if (it->starts_with("-")) {

      return std::unexpected(ParseArgsError::unknown_option);
    } else {

      options.src_paths.emplace_back(*it);
    }
  }

  if (options.src_paths.size() < 2) {

    return std::unexpected(ParseArgsError::missing_arguments);
  } else if ((options.src_paths.size() != 2) && (options.compression == Options::CompressionType::DECOMPRESS)){

    return std::unexpected(ParseArgsError::extra_args);
  } else {

    options.dest_path = options.src_paths.back();
    options.src_paths.pop_back();
  }

  return options;
}

std::string get_decompression_command(const std::string& source_path) {

  size_t extension_limiter = source_path.find_last_of('.');

  if (extension_limiter == std::string::npos) {

    return "";
  }

  std::string compression_type = source_path.substr(extension_limiter, source_path.size() - extension_limiter);

  if (compression_type == ".gz") {

    return "gzip";
  } else if (compression_type == ".bz2") {

    return "bzip2";
  } else if (compression_type == ".xz") {

    return "xz";
  } else {

    return "";
  }
}