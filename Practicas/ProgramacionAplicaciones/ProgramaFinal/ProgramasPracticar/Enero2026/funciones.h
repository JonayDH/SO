#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <string>
#include <expected>
#include <system_error>

bool isdirectory(const std::string& path);
std::string getfilename(const std::string& path);

std::expected<std::string, std::system_error> copyscript(const std::string& file_path, const std::string& directory_path, mode_t dst_perms = 0600);
std::unexpected<std::system_error> system_error_from_errno(std::string context);

#endif