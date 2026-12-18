#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <expected>
#include <string>
#include <atomic>
#include <stop_token>

std::expected<void, int> copy_file(std::string src_file, std::string dst_file, std::atomic<bool>& elf_flag, std::stop_token stop_token);
bool file_exists(const std::string& path);
void copy_hexdump(std::string src_path, std::string dest_path, std::atomic<bool>& elf_flag, int& copy_error, std::stop_token stop_token);
void wait_for_signals(std::stop_token stop_stoken, const std::atomic<bool>& elf_flag, std::stop_source copy_stop);
#endif