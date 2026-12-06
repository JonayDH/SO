#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <filesystem>
#include <fcntl.h>
#include <iostream>
#include <format>
#include <vector>
#include <sys/wait.h>
#include <cstdint>
#include <system_error>
#include <atomic>

#include "funciones.h"

bool IsDirectory(const std::string& path) {

  struct stat st;

  if (stat(path.c_str(), &st) == -1) {

    return false;
  }

  if (S_ISDIR(st.st_mode)) {

    return true;
  } else {

    return false;
  }
}

std::string GetFileName(const std::string& path) {

  std::filesystem::path aux = path;

  return aux.filename().string();
}

std::string GetDestPath(const std::string& source, const std::string& dest) {

  std::filesystem::path source_aux = source;
  std::filesystem::path dest_aux = dest;

  dest_aux /= GetFileName(source);
    
  return dest_aux.string();
}

void CopyWorker(const std::string& source, const std::string& dest, std::atomic<size_t>& bytes_copied, std::stop_token token, std::expected<void, std::system_error>& resultado) {

  resultado = CopyFile(source, dest, bytes_copied, token);
}

void WaitForSignals(std::stop_token stop_token, sigset_t signal_set, std::stop_source cancelacion, std::atomic<size_t>& bytes_copied, size_t total_size) {

  siginfo_t signal_info{};

  while (!stop_token.stop_requested()) {

    int result = sigwaitinfo(&signal_set, &signal_info);

    if (result == -1) {

      std::cerr << "Error al esperar las señales" << std::endl;
      cancelacion.request_stop();
    }

    if (signal_info.si_signo == SIGUSR1) {

      std::cout << std::format("Bytes copiados: {} Tamaño total: {}", bytes_copied.load(), total_size) << std::endl;
    }

    if (signal_info.si_signo == SIGTERM) {

      cancelacion.request_stop();
    }
  }
}

std::unexpected<std::system_error> SystemErrorFromErrno(const std::string& context) {

  return std::unexpected(std::system_error(errno, std::system_category(), std::move(context)));
}

size_t GetFileSize(const std::string& path) {

  struct stat st;

  if (stat(path.c_str(), &st) == -1) {

    return 0;
  }

  return st.st_size;
}

std::expected<void, std::system_error> CopyFile(const std::string& src_path, const std::string& dst_path, std::atomic<size_t>& bytes_copied, std::stop_token token, mode_t dst_perms) {

  int fd_src = open(src_path.c_str(), O_RDONLY);
  
  if (fd_src == -1) {

    return SystemErrorFromErrno(std::format("No se pudo abrir el fichero {}", src_path));
  }

  int fd_dst = open(dst_path.c_str(), O_WRONLY | O_TRUNC | O_CREAT, dst_perms);
  
  if (fd_dst == -1) {

    auto aux = SystemErrorFromErrno(std::format("No se pudo abrir el fichero {}", dst_path));

    close(fd_src);

    return aux;
  }

  ssize_t bytes_read{};
  size_t total_read{};
  size_t bytes_need_read{512};

  ssize_t bytes_write{};
  size_t total_write{};
  size_t bytes_need_write{};

  std::vector<uint8_t> buffer;

  while (true) {

    buffer.resize(bytes_need_read);

    if (token.stop_requested()) {

      auto aux = SystemErrorFromErrno(std::format("La copia fue cancelada"));

      close(fd_src);
      close(fd_dst);

      unlink(dst_path.c_str());

      return aux;
    }

    while (total_read < bytes_need_read) {

      bytes_read = read(fd_src, buffer.data() + total_read, bytes_need_read - total_read);

      if (bytes_read == -1 ) {

        auto aux = SystemErrorFromErrno(std::format("No se pudo leer el fichero {}", src_path));

        close(fd_src);
        close(fd_dst);

        return aux;
      } else if (bytes_read == 0) {

        break;
      }

      total_read += static_cast<size_t>(bytes_read);
    }

    buffer.resize(total_read);
    bytes_need_write = total_read;

    while (total_write < bytes_need_write) {

      bytes_write = write(fd_dst, buffer.data() + total_write, bytes_need_write - total_write);

      if (bytes_write == -1) {

        auto aux = SystemErrorFromErrno(std::format("No se pudo escribir el fichero {}", dst_path));

        close(fd_src);
        close(fd_dst);

        return aux;
      } else if (bytes_write == 0) {

        break;
      }

      total_write += static_cast<size_t>(bytes_write);
      bytes_copied += static_cast<size_t>(bytes_write);
    }

    if (bytes_read == 0) {

      close(fd_src);
      close(fd_dst);

      break;
    }

    bytes_read = 0;
    total_read = 0;
    bytes_need_read = 512;

    bytes_write = 0;
    total_write = 0;
    bytes_need_write = 0;
  }

  return {};
}
