#include <string>
#include <iostream>
#include <filesystem>
#include <format>
#include <system_error>
#include <errno.h>
#include <cerrno>
#include <expected>
#include <exception>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <print>
#include <thread>

#include "funciones.h"

int protected_main(int argc, char* argv[]) {

  sigset_t signal_set;

  sigemptyset(&signal_set);
  sigaddset(&signal_set, SIGTERM);
  sigaddset(&signal_set, SIGUSR1);

  int error = pthread_sigmask(SIG_BLOCK, &signal_set, NULL);

  if (error != 0) {

    std::cerr << "Error al bloquear las señales." << std::endl;
    return EXIT_FAILURE;
  }

  if (argc != 3) {

    std::cerr << "uso: ./filecopy archivo_origen directorio_destino." << std::endl;
    return EXIT_FAILURE;
  }

  std::string source = argv[1];
  std::string dest = argv[2];

  if (!IsDirectory(dest)) {

    std::cerr << "El destino tiene que ser un directorio." << std::endl;
    return EXIT_FAILURE;
  } else {

    dest = GetDestPath(source, dest);
  }

  std::stop_source cancelacion{};
  std::atomic<size_t> bytes_copiados{};
  size_t total_size = GetFileSize(source);

  std::expected<void, std::system_error> resultado{};

  {
    std::jthread signal_thread(WaitForSignals, signal_set, cancelacion, std::ref(bytes_copiados), total_size);
  
    {
      std::jthread copy_thread(CopyWorker, std::cref(source), std::cref(dest), std::ref(bytes_copiados), cancelacion.get_token(), std::ref(resultado));
    }
  
    signal_thread.request_stop();
  }

  if (!resultado.has_value()) {

    std::cerr << "Error al copiar: " << resultado.error().what() << std::endl;
    return EXIT_FAILURE;
  }
  
  int pid = fork();

  if (pid == -1) {

    std::cerr << "No se pudo crear un proceso hijo." << std::endl;
    return EXIT_FAILURE;
  } else if (pid == 0) {

    // Proceso hijo

    std::string fichero_info = dest + ".info";

    int fd_info = open(fichero_info.c_str(), O_WRONLY | O_TRUNC | O_CREAT, 0600);

    if (fd_info == -1) {

      _exit (1);
    }

    dup2(fd_info, STDOUT_FILENO);
    close(fd_info);

    execlp("wc", "wc", "-c", dest.c_str(), nullptr);

    _exit(1);

  } else {

    // Proceso padre

    int status;
    
    waitpid(pid, &status, 0);

    if (WIFEXITED(status)) {

      int exit_code = WEXITSTATUS(status);

      if (exit_code == 0) {

        return EXIT_SUCCESS;
      } else {

        std::println("Hijo terminó con código {}", exit_code);
        return EXIT_FAILURE;
      }
    }

    else if (WIFSIGNALED(status)) {

      int signal = WTERMSIG(status);
      std::println("Hijo terminado por señal {}", signal);
    }
  }

  return EXIT_SUCCESS;
}

int main(int argc, char* argv[]) {

  try {

    return protected_main(argc, argv);
  }

  catch (const std::system_error& e) {

    std::cerr << std::format("Error inesperado ({}): {}", e.code().value(), e.what()) << std::endl;
  }

  catch (const std::exception& e) {

    std::cerr << std::format("Error inesperado: {}", e.what()) << std::endl;
  }

  return EXIT_FAILURE;
}