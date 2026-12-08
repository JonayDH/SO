#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stop_token>
#include <sys/wait.h>
#include <atomic>

void WaitForSignals(std::stop_token stop_token, sigset_t signal_set, std::stop_source stop_contador, std::atomic<double>& contador);
void CountInfinite(std::atomic<double>& contador, std::stop_token stop_token);

bool IsSameFile(const std::string& path1, const std::string& path2);

bool IsRegularFile(const std::string& path);
bool IsDirectory(const std::string& path);

size_t GetFileSize(const std::string& path);

void CheckLineFile(const std::string& source_path, const std::string& dest_path, mode_t dst_perms = 0644);

#endif