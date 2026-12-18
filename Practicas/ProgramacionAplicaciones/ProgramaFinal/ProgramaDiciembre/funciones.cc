#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <cerrno>
#include <vector>
#include <cstdint>
#include <iostream>
#include <sys/wait.h>
#include <signal.h>

#include "funciones.h"

std::expected<void, int> copy_file(std::string src_file, std::string dst_file, std::atomic<bool>& elf_flag, std::stop_token stop_token) {

  int fd_src = open(src_file.c_str(), O_RDONLY);

  if (fd_src == -1) {

    return std::unexpected(errno);
  }

  int fd_dest = open(dst_file.c_str(), O_WRONLY | O_TRUNC | O_CREAT, 0644);

  if (fd_dest == -1 ) {

    auto error = errno;
    close(fd_src);
    return std::unexpected(error);
  }

  ssize_t bytes_read{};
  size_t total_bytes_read{};
  size_t bytes_needed_read{65536};

  ssize_t bytes_write{};
  size_t total_bytes_write{};
  size_t bytes_needed_write{};

  std::vector<uint8_t> buffer{};

  bool first{true};

  while (true) {

    buffer.resize(bytes_needed_read);

    while (total_bytes_read < bytes_needed_read) {

      bytes_read = read(fd_src, buffer.data() + total_bytes_read, bytes_needed_read - total_bytes_read);

      if (bytes_read == -1) {

        auto error = errno;

        close(fd_src);
        close(fd_dest);
        return std::unexpected(error);
      }

      if (bytes_read == 0) {

        break;
      }

      total_bytes_read += static_cast<size_t>(bytes_read);
    }

    if (buffer.size() >= 4 && first == true) {

      if ((buffer[0] == 127) && (buffer[1] == 69) && (buffer[2] == 76) && (buffer[3] == 70)) {

        elf_flag = true;
      }

      first = false;
    }

    if (stop_token.stop_requested()) {

      close(fd_src);
      close(fd_dest);

      std::cout << "Se ha cancelado la copia." << std::endl;

      return {};
    }

    buffer.resize(total_bytes_read);
    bytes_needed_write = total_bytes_read;

    while (total_bytes_write < bytes_needed_write) {

      bytes_write = write(fd_dest, buffer.data() + total_bytes_write, bytes_needed_write - total_bytes_write);

      if (bytes_write == -1) {

        auto error = errno;

        close(fd_src);
        close(fd_dest);
        return std::unexpected(error);
      }

      if (bytes_write == 0) {

        break;
      }

      total_bytes_write += static_cast<size_t>(bytes_write);
    }

    if (bytes_read == 0) {

      close(fd_src);
      close(fd_dest);
      break;
    }

    bytes_read = 0;
    total_bytes_read = 0;
    bytes_needed_read = 65536;

    bytes_write = 0;
    total_bytes_write = 0;
    bytes_needed_write = 0;

    buffer.clear();
  }

  return{};
}

bool file_exists(const std::string& path) {

  struct stat st;

  if (stat(path.c_str(), &st) == -1) {

    return false;
  }

  return true;
}

void copy_hexdump(std::string src_path, std::string dest_path, std::atomic<bool>& elf_flag, int& copy_error, std::stop_token stop_token) {

  std::string dest_aux = dest_path + ".hex";

  copy_error = 0;

  auto result = copy_file(src_path, dest_path, elf_flag, stop_token);

  if (!result.has_value()) {

    copy_error = result.error();
  }

  if (elf_flag) {

    std::cout << "Se detectó un archivo de texto." << std::endl;
  }

  int pipefd[2];
  int result_pipe = pipe(pipefd);

  if (result_pipe == -1) {

    std::cerr << "Error al crear la tubería." << std::endl;
    return;
  }

  pid_t pid = fork();

  if (pid == -1) {

    std::cerr << "No se pudo crear el proceso hijo." << std::endl;
    close(pipefd[0]);
    close(pipefd[1]);
    
    return;
  } else if (pid == 0) {

    close(pipefd[1]);

    dup2(pipefd[0], STDIN_FILENO);
    close(pipefd[0]);

    int fd_dest = open(dest_aux.c_str(), O_WRONLY | O_TRUNC | O_CREAT, 0644);

    if (fd_dest == -1) {

      std::cerr << "No se pudo abrir el fichero de destino." << std::endl;
      _exit(1);
    }

    dup2(fd_dest, STDOUT_FILENO);
    close(fd_dest);

    execlp("hexdump", "hexdump", "-C", nullptr);

    _exit(1);
  } else {

    close(pipefd[0]);

    int fd_src = open(src_path.c_str(), O_RDONLY);

    if (fd_src == -1) {

      copy_error = errno;
      return;
    }

    ssize_t bytes_read{};
    size_t total_bytes_read{};
    size_t bytes_needed_read{32180};

    ssize_t bytes_write{};
    size_t total_bytes_write{};
    size_t bytes_needed_write{};

    std::vector<uint8_t> buffer{};

    while (true) {

      buffer.resize(bytes_needed_read);

      while (total_bytes_read < bytes_needed_read) {

        bytes_read = read(fd_src, buffer.data() + total_bytes_read, bytes_needed_read - total_bytes_read);

        if (bytes_read == -1) {

          auto error = errno;

          close(fd_src);
          close(pipefd[1]);

          int status;

          waitpid(pid, &status, 0);

          if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {

            return;
          } else {

            std::cerr << "algo salio mal" << std::endl;
          }

          copy_error = error;
          return;
        }

        if (bytes_read == 0) {

          break;
        }

        total_bytes_read += static_cast<size_t>(bytes_read);
      }

      if (stop_token.stop_requested()) {

        close(fd_src);

        std::cout << "Se ha cancelado la copia." << std::endl;
        break;
      }

      buffer.resize(total_bytes_read);
      bytes_needed_write = total_bytes_read;

      while (total_bytes_write < bytes_needed_write) {

        bytes_write = write(pipefd[1], buffer.data() + total_bytes_write, bytes_needed_write - total_bytes_write);

        if (bytes_write == -1) {

          auto error = errno;

          close(fd_src);
          close(pipefd[1]);

          int status;

          waitpid(pid, &status, 0);

          if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {

            return;
          } else {

            std::cerr << "algo salio mal" << std::endl;
          }

          copy_error = error;
          return;
        }

        if (bytes_write == 0) {

          break;
        }

        total_bytes_write += static_cast<size_t>(bytes_write);
      }

      if (bytes_read == 0) {

        close(fd_src);
        break;
      }

      bytes_read = 0;
      total_bytes_read = 0;
      bytes_needed_read = 65536;

      bytes_write = 0;
      total_bytes_write = 0;
      bytes_needed_write = 0;

      buffer.clear();
    }

    close(pipefd[1]);

    int status;

    waitpid(pid, &status, 0);

    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {

    } else {

      std::cerr << "algo salio mal" << std::endl;
      copy_error = status;
    }
  }
  return;
}

void wait_for_signals(std::stop_token stop_stoken, const std::atomic<bool>& elf_flag, std::stop_source copy_stop) {

  sigset_t signal_set;

  sigemptyset(&signal_set);
  sigaddset(&signal_set, SIGTERM);
  sigaddset(&signal_set, SIGPIPE);

  int error = pthread_sigmask(SIG_BLOCK, &signal_set, nullptr);

  if (error != 0) {

    std::cerr << "No se pudieron bloquear las señales." << std::endl;
    copy_stop.request_stop();
  }

  while (!stop_stoken.stop_requested()) {

    siginfo_t signal_info;

    timespec timeout{.tv_sec = 0, .tv_nsec = 100'000'000};

    int signo = sigtimedwait(&signal_set, &signal_info, &timeout);

    if (signo == -1) {

      if (errno == EAGAIN || errno == EINTR) {

        continue;
      }
      
      std::cerr << "Error esperando las señales." << std::endl;
      copy_stop.request_stop();
    }

    if (signo == SIGTERM && elf_flag == false) {

      std::cerr << "Se ha cancelado la copia." << std::endl;
      copy_stop.request_stop();
    }
  }
}