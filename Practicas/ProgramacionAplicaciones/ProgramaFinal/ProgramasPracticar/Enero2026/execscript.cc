#include <iostream>
#include <system_error>
#include <format>
#include <signal.h>
#include <atomic>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>

#include "funciones.h"

int protected_main(int argc, char* argv[]) {

  std::atomic<bool> quit{false};

  sigset_t signal_set;
  siginfo_t signal_info;

  sigemptyset(&signal_set);
  sigaddset(&signal_set, SIGUSR1);
  sigaddset(&signal_set, SIGTERM);

  if (sigprocmask(SIG_BLOCK, &signal_set, NULL) == -1) {

    std::cerr << "No se pudo bloquear las señales." << std::endl;
    return EXIT_FAILURE;
  }

  std::string script_path{};
  std::string directory_path{};

  switch (argc) {

    case 3: {

      script_path = argv[1];
      directory_path = argv[2];
      break;
    }

    default: {

      std::cerr << "Número de argumentos incorrecto" << std::endl;
      return EXIT_FAILURE;
    }
  }

  if (!isdirectory(directory_path)) {

    std::cerr << directory_path << " tiene que ser un directorio." << std::endl;
    return EXIT_FAILURE;
  }

  while (!quit) {

    int result_sign = sigwaitinfo(&signal_set, &signal_info);

    if (result_sign == -1) {

      std::cerr << "No se pudo esperar las señales." << std::endl;
      return EXIT_FAILURE;
    } else if (result_sign == SIGTERM) {

      quit = true;
    } else if (result_sign == SIGUSR1) {
    

      auto result = copyscript(script_path, directory_path);

      std::string aux{};

      if (!result.has_value()) {

        std::cerr << "Ha habido un error en la copia." << std::endl;
        continue;
      } else {

        aux = result.value();

        if (!aux.starts_with("#!")) {

          std::cerr << "El archivo no se identifica como un script" << std::endl;
          continue;
        }

        aux = aux.substr(2, aux.size() - 2);

        int pid = fork();

        if (pid == -1) {

          std::cerr << "Error al crear un proceso hijo." << std::endl;
          continue;
        } else if (pid == 0) {

          // Proceso hijo

          std::string script_name = getfilename(script_path);
          std::string script_out = directory_path + "/" + script_name + ".out";
          std::string script_err = directory_path + "/" + script_name + ".err";

          int fd_script_out = open(script_out.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);

          if (fd_script_out == -1) {

            std::cerr << "Error al abrir el fichero" << std::endl;
            _exit(1);
          } 

          int fd_script_err = open(script_err.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);

          if (fd_script_err == -1) {

            close(fd_script_out);
            std::cerr << "Error al abrir el fichero" << std::endl;
            _exit(1);
          }

          if(dup2(fd_script_out, STDOUT_FILENO) == -1) {

            close(fd_script_out);
            close(fd_script_err);

            _exit(1);
          }

          if(dup2(fd_script_err, STDERR_FILENO) == -1) {

            close(fd_script_out);
            close(fd_script_err);

            _exit (1);
          };

          close(fd_script_out);
          close(fd_script_err);

          char* args[] = {const_cast<char*>(aux.c_str()),const_cast<char*>(script_path.c_str()), nullptr};
          execv(aux.c_str(), args);

          std::exit(1);
        } else {

          // Proceso padre

          int status{};
          pid_t result_wait = waitpid(pid, &status, 0);

          if (result_wait == -1) {

            if (errno != EINTR && errno != ECHILD) {

              std::cerr << "Error al esperar al proceso hijo." << std::endl;
            }
          } else if (WIFEXITED(status)) {

            int exit_code = WEXITSTATUS(status);
            std::cerr << std::format("Hijo terminó con código {}", exit_code) << std::endl;
          } else if (WIFSIGNALED(status)) {

            int signal = WTERMSIG(status);
            std::cerr << std::format("Hijo terminado por señal {}", signal) << std::endl;
          }
        }
      }
    }
  }

  return EXIT_SUCCESS;
}

int main(int argc, char* argv[]) {

  try {

    return protected_main(argc, argv);
  }

  catch (const std::system_error& e) {

    std::cerr << std::format("error inesperado ({}): {}", e.code().value(), e.what()) << std::endl;
  }

  catch (const std::exception& e) {

    std::cerr << std::format("error inesperado: {}", e.what()) << std::endl;
  }

  return EXIT_FAILURE;
}