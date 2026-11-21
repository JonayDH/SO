#include <unistd.h>

#include "class.h"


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

    default:

      return "unknown";
  }
}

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

std::optional<std::string> get_enviroment_variable(const std::string& name) {

  char* value = getenv(name.c_str());

  if (value) {

    return std::string(value);
  } else {

    return std::nullopt;
  }
}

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

      return "unknown";
  }
}