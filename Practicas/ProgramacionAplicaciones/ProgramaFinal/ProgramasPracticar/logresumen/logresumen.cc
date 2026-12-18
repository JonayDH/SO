#include <system_error> // EXIT_FAILURE
#include <iostream>
#include <print>
#include <vector>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// NUEVO
#include <sys/wait.h>
#include <signal.h>
// NUEVO

#include <thread>

#include "funciones.h"

int protected_main(int argc, char* argv[]) {

  if (argc < 3) {

    std::cerr << "Número de parámetros insuficiente." << std::endl;
    return EXIT_FAILURE;
  }

  if (!parse_arguments(argc, argv)) {

    std::cerr << "Hay un error con los argumentos." << std::endl;
    return EXIT_FAILURE;
  }

  // NUEVO
  sigset_t signal_set;

  sigemptyset(&signal_set);
  sigaddset(&signal_set, SIGPIPE);
  sigaddset(&signal_set, SIGUSR1);
  sigaddset(&signal_set, SIGTERM);

  if (pthread_sigmask(SIG_BLOCK, &signal_set, NULL) == -1) {

    // Error al bloquear señales...
    std::cerr << "Error al bloquear la señales." << std::endl;
    return EXIT_FAILURE;
  }

  // NUEVO



  std::vector<Progress> progreso{};

  std::stop_source copy_stop{};
  std::atomic<int> ficheros_procesados{};
  bool copy_failed{false};

  {
    std::jthread signal_thread(wait_for_signals, signal_set, copy_stop, std::cref(ficheros_procesados)); // Un hilo

    { // Las llaves son para que el hilo termine antes de que llegue al main()
      std::jthread worker_thread(copy_worker, std::ref(progreso), std::cref(ficheros_procesados), argc, argv, copy_stop.get_token(), std::ref(copy_failed)); // Hilo que hace las copias
    }

  //void wait_for_signals(std::stop_token stop_token, sigset_t signal_set, std::stop_source copy_stop, const std::atomic<int>& ficheros_procesados); // 
  //void copy_worker(std::vector<Progress>& progreso, const std::atomic<int>& ficheros_procesados, int argc, char* argv[], std::stop_token stop_token, bool& copy_failed);

    signal_thread.request_stop(); //dejar de pedir -> apagar el hilo
  }

    // Tuberías y hijos:
    //2.a
    int pipefd[2];
    
    int pipe_result = pipe(pipefd);
    
    if (pipe_result == -1) {
      
      std::cerr << "Error al crear la tubería" << std::endl;
      return EXIT_FAILURE;
    }
    
    pid_t pid = fork(); // Crear el proceso hijo (si puede)

    if (pid == -1) {
      
      std::cerr << "No se pudo crear el hijo" << std::endl;
      EXIT_FAILURE;
    } else if (pid == 0) {
      // 2.b
      close(pipefd[1]); // Se cierra porque no se necesita, el hijo solo lee lo q le pone el padre
      
      dup2(pipefd[0], STDIN_FILENO); // Lo que hay en STDIN_FILENO lo redirige a pipefd[0]
      close(pipefd[0]);

      int fd = open(get_file_path("resumen.txt.gz",argv[1]).c_str(), O_WRONLY | O_TRUNC | O_CREAT, 0644);

      dup2(fd, STDOUT_FILENO);
      close(fd);

      //char* args[] = {const_cast<char*>("gzip"), const_cast<char*>("-c"), nullptr};
      //execlp("gzip", "gzip", "-c", get_file_path("resumen.txt.gz",argv[1]).c_str(), nullptr);

      char gzip[] = "gzip";
      char opcion[] = "-c";
      char* args[] = {gzip, opcion, nullptr};

      execvp(gzip, args);

      _exit(EXIT_FAILURE);
    } else {

      close(pipefd[0]);
      
      //NUEVO
      int fd_read = open(get_file_path("resumen.txt",argv[1]).c_str(), O_RDONLY);
            
      ssize_t bytes_read{};
      size_t total_bytes_read{};
      size_t bytes_needed_read{1024};

      ssize_t bytes_write{};
      size_t total_bytes_write{};
      size_t bytes_needed_write{};

      std::vector<uint8_t> buffer{};

      while (true) {

        buffer.resize(bytes_needed_read);
        
        while (total_bytes_read < bytes_needed_read) {
        
          bytes_read = read(fd_read, buffer.data() + total_bytes_read, bytes_needed_read - total_bytes_read);

          if (bytes_read == 0) {

            break;
          }

          total_bytes_read += static_cast<size_t>(bytes_read);
        }

        buffer.resize(total_bytes_read);
        bytes_needed_write = total_bytes_read;

        while (total_bytes_write < bytes_needed_write) {
        
          bytes_write = write(pipefd[1], buffer.data() + total_bytes_write, bytes_needed_write - total_bytes_write);

          if (bytes_write == 0) {

            break;
          }

          total_bytes_write += static_cast<size_t>(bytes_write);
        }

        if (bytes_read == 0) {

          break;
        }

        bytes_read = 0;
        total_bytes_read = 0;
        bytes_needed_read = 1024;

        bytes_write = 0;
        total_bytes_write = 0;
        bytes_needed_write = 0;

        buffer.clear();
      }

      close(fd_read);
      close(pipefd[1]);

      int status;
      
      waitpid(pid, &status, 0);

      if (WIFEXITED(status)) {

        int exit_code = WEXITSTATUS(status);
        std::println("Hijo terminó con código {}", exit_code);
      } else if (WIFSIGNALED(status)) {

        int signal = WTERMSIG(status);
        std::println("Hijo terminado por señal {}", signal);
      }
      //NUEVO
    }

  return EXIT_SUCCESS;
}

int main(int argc, char* argv[]) {

  try {

    return protected_main(argc, argv);
  }
  
  catch (const std::system_error& e) {

    std::println(stderr, "error inesperado ({}): {}",  e.code().value(), e.what());
  }

  catch (const std::exception& e) {

    std::println(stderr, "error inesperado: {}", e.what());
  }

  return EXIT_FAILURE;
}