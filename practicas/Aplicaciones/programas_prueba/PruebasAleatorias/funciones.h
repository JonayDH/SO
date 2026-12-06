#ifndef FUNCIONES_H
#define FUCNIONES_H

#include <expected>
#include <system_error>

std::unexpected<std::system_error> SystemErrorFromErrno(const std::string& context);
bool IsDirectory(const std::string& path);
std::expected<void,std::system_error> Copy(const std::string& source_path, const std::string& dest_path, mode_t dst_perms = 0644);
bool IsSameFile(const std::string& path1, const std::string& path2);
#endif