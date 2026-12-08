#include <iostream>
#include <format>

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include <fcntl.h>

#include <cstdint>
#include <vector>

#include <print>

#include "funciones.h"

void WaitForSignals(std::stop_token stop_token, sigset_t signal_set, std::stop_source stop_contador, std::atomic<double>& contador) {

  while (!stop_token.stop_requested()) {

    siginfo_t signal_info;
    timespec timeout{.tv_sec = 0, .tv_nsec = 100'000'000};

    int signo = sigtimedwait(&signal_set, &signal_info, &timeout);

    if (signo == -1) {

      if (errno == EAGAIN || errno == EINTR) {

        continue;
      }

      std::cerr << std::format("Error al esperar las señales.") << std::endl;
    }

    if (signo == SIGUSR1) {

      std::cout << std::format("Contador: {}", contador.load()) << std::endl;
    }

    if (signo == SIGUSR2) {

      contador = contador / 2;
      std::cout << std::format("Contador dividido: {}", contador.load()) << std::endl;
    }

    if (signo == SIGTERM) {

      std::cout << std::format("Contador parado: {}", contador.load()) << std::endl;
      stop_contador.request_stop();
    }
  }
}

void CountInfinite(std::atomic<double>& contador, std::stop_token stop_token) {

  while (!stop_token.stop_requested()) {

    contador = contador + 0.01;
  }
}

bool IsSameFile(const std::string& path1, const std::string& path2) {

  struct stat st1;
  struct stat st2;

  if ((stat(path1.c_str(), &st1) == -1) || (stat(path2.c_str(), &st2) == -1)) {

    return false;
  }

  if ((st1.st_dev == st2.st_dev) && (st1.st_ino == st2.st_ino)) {

    return true;
  }

  return false;
}

bool IsRegularFile(const std::string& path) {

  struct stat st;

  if (stat(path.c_str(), &st) == -1) {

    return false;
  }

  if (S_ISREG(st.st_mode)) {

    return true;
  }

  return false;
}

bool IsDirectory(const std::string& path) {

  struct stat st;

  if (stat(path.c_str(), &st) == -1) {

    return false;
  }

  if (S_ISDIR(st.st_mode)) {

    return true;
  }

  return false;
}

size_t GetFileSize(const std::string& path) {

  struct stat st;

  if (stat(path.c_str(), &st) == -1) {

    return 0;
  }

  return st.st_size;
}

/**
  * @brief Función que lea y que luego mediante un proceso hijo escriba la salida de wc -l sobre el fichero leido y que luego guarde el resultado en otro fichero
  * 
  * @param source_path
  * @param dest_path
  * @param dst_perms
  * 
  */
void CheckLineFile(const std::string& source_path, const std::string& dest_path, mode_t dst_perms) {

  int pipefd[2];

  int result_pipe = pipe(pipefd);

  if (result_pipe == -1) {

    std::cerr << "Error al crear la tubería" << std::endl;
    return;
  }

  pid_t pid = fork();

  if (pid == -1) {
  
    std::cerr << "No se pudo crear el proceso hijo" << std::endl;
    close(pipefd[0]);
    close(pipefd[1]);
  } else if (pid == 0) {

    close(pipefd[1]);
    
    dup2(pipefd[0], STDIN_FILENO); // Redirige la entrada de STDIN_FILENO a la tubería de lectura pipefd0;
    close(pipefd[0]);

    int fd_dest = open(dest_path.c_str(), O_WRONLY | O_TRUNC | O_CREAT, dst_perms);

      if (fd_dest == -1) {

      std::cerr << std::format("No se ha podido abrir el fichero '{}'", dest_path) << std::endl;
      _exit(1);
    }
    
    dup2(fd_dest, STDOUT_FILENO);
    close(fd_dest);

    execlp("wc", "wc", "-l", nullptr); 

    _exit(1); //Si se llega aqui falló
  } else {

    close(pipefd[0]);

    int fd_source = open(source_path.c_str(), O_RDONLY);

    if (fd_source == -1) {

      std::cerr << std::format("No se ha podido abrir el fichero '{}'", source_path) << std::endl;
      close(pipefd[1]);
      return;
    }

    ssize_t bytes_read{};
    size_t bytes_needed_read{1024};
    size_t total_bytes_read{};

    std::vector<uint8_t> buffer{};
    
    ssize_t bytes_write{};
    size_t bytes_needed_write{};
    size_t total_bytes_write{};

    while (true) {

      buffer.resize(bytes_needed_read);

      while (total_bytes_read < bytes_needed_read) {

        bytes_read = read(fd_source, buffer.data() + total_bytes_read, bytes_needed_read - total_bytes_read);

        if (bytes_read == -1) {

          std::cerr << std::format("No se ha podido leer el fichero '{}'", source_path) << std::endl;
          close(pipefd[1]);
          return;
        }

        if (bytes_read == 0) {
          
          break;
        }

        total_bytes_read += static_cast<size_t>(bytes_read);
      }

      buffer.resize(total_bytes_read);
      bytes_needed_write = total_bytes_read;

      if (total_bytes_read == 0) {

        break;
      }

      while (total_bytes_write < bytes_needed_write) {

        bytes_write = write(pipefd[1], buffer.data() + total_bytes_write, bytes_needed_write - total_bytes_write);

        if (bytes_write == -1) {

          std::cerr << std::format("No se ha podido escribir la tuberia '{}'", pipefd[1]) << std::endl;
          close(pipefd[1]);
          return;
        }

        if (bytes_write == 0) {
          
          break;
        }

        total_bytes_write += static_cast<size_t>(bytes_write);
      }

      bytes_read = 0;
      bytes_needed_read = 1024;
      total_bytes_read = 0;

      buffer.clear();
    
      bytes_write = 0;
      bytes_needed_write = 0;
      total_bytes_write = 0;
    }

    close(pipefd[1]);
    close(fd_source);

    int status;
    waitpid(pid, &status, 0);

    if (WIFEXITED(status)) {

      int exit_code = WEXITSTATUS(status);
      std::println("Hijo terminó con código {}", exit_code);
    } else if (WIFSIGNALED(status)) {

      int signal = WTERMSIG(status);
      std::println("Hijo terminado por señal {}", signal);
    }
  }
}