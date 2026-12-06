#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <string>
#include <expected>
#include <system_error>
#include <stop_token>
#include <atomic>

bool IsDirectory(const std::string& path);
std::string GetFileName(const std::string& path);
std::string GetDestPath(const std::string& source, const std::string& dest);
void WaitForSignals(std::stop_token stop_token, sigset_t signal_set, std::stop_source cancelacion, std::atomic<size_t>& bytes_copied, size_t total_size);
void CopyWorker(const std::string& source, const std::string& dest, std::atomic<size_t>& bytes_copied, std::stop_token token, std::expected<void, std::system_error>& resultado);
std::expected<void, std::system_error> CopyFile(const std::string& src_path, const std::string& dst_path, std::atomic<size_t>& bytes_copied, std::stop_token token, mode_t dst_perms = 0600);
std::unexpected<std::system_error> SystemErrorFromErrno(const std::string& context);
size_t GetFileSize(const std::string& path);
#endif