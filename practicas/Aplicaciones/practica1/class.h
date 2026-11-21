#ifndef CLASS_H
#define CLASS_H

#include <string>
#include <optional>

struct Options {

  enum class CompressionType {

    NONE,
    GZIP,
    BZIP2,
    XZ
  };

  CompressionType compression = CompressionType::NONE;
  std::string source_path;
  std::string dest_path;
};

enum class ParseArgsError {

  unknown_option,
  multiple_compression_options,
  missing_arguments,
  too_many_arguments,
};

std::string get_compression_command(Options::CompressionType compression);
std::optional<std::string> find_command(std::string_view command);
std::optional<std::string> get_enviroment_variable(const std::string& name);
std::string get_compression_extension(Options::CompressionType compression);

#endif