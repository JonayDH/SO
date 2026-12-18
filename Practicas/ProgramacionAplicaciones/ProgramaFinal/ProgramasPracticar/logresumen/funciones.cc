#include <vector>
#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstdint>
#include <fcntl.h>
#include <format>
#include <iostream>
#include <filesystem>
#include <print>
#include <sys/wait.h>
#include <system_error>

#include "funciones.h"

bool parse_arguments(int argc, char* argv[]){

  std::vector<std::string> args(argv + 1, argv + argc);
  bool first{true};

  for (auto it = args.begin(), end = args.end(); it != end; ++it) {
    
    if (first) {

      if (!is_directory(*it)) {

        return false;
      }

      first = false; // Ya no es el primero
    } else {

      if (!is_regular_file(*it)) {
        
        return false;
      }
    }
  }

  return true;
}

bool is_directory(const std::string& path) {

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

bool is_regular_file(const std::string& path) {

  struct stat st;
  
  if (stat(path.c_str(), &st) == -1) {

    return false;
  }

  if (S_ISREG(st.st_mode)) {

    return true;
  } else {

    return false;
  }
}

std::unexpected<std::system_error> system_error_from_errno(std::string context) {

  return std::unexpected(std::system_error(errno, std::system_category(), std::move(context)));
}


std::expected<void, std::system_error> read_file(const std::string& file_path, size_t& total_bytes_read, size_t& total_bytes_jump, std::stop_token stop_token) {

  int fd = open(file_path.c_str(), O_RDONLY);
  
  if (fd == -1) {

    return system_error_from_errno(std::format("No se pudo abrir el fichero: {}", file_path));
  }

  ssize_t bytes_read{};
  size_t bytes_partial_read{};
  size_t bytes_needed_read{1024};

  std::vector<uint8_t> buffer;

  while (true) {

    buffer.resize(bytes_needed_read);

    while(bytes_partial_read < bytes_needed_read) {
      
      bytes_read = read(fd, buffer.data() + bytes_partial_read, bytes_needed_read - bytes_partial_read);

      if (bytes_read == -1) {

        auto aux = system_error_from_errno(std::format("Error al leer el fichero: {}", file_path));
        close(fd);
        return aux;
      }
      
      if (bytes_read == 0) {

        break;
      } 

      bytes_partial_read += static_cast<size_t>(bytes_read);
      total_bytes_read += static_cast<size_t>(bytes_read);
    }

    if (stop_token.stop_requested()) {

      close(fd);
      break;
    }

    for (size_t i{}; i < buffer.size(); i++) {

      if (buffer[i] == '\n') {

        total_bytes_jump++;
      }
    }

    if (bytes_read == 0) {

      close(fd);
      break;
    }

    bytes_read = 0;
    bytes_needed_read = 1024;
    bytes_partial_read = 0;
    buffer.clear();
  }

  return {};
}

std::expected<void, std::system_error> informe_write(const std::string& ruta, const std::vector<Progress>& progresos) {

  int fd{};

  fd = open(ruta.c_str(), O_WRONLY | O_TRUNC | O_CREAT, 0644);

  if (fd == -1) {

    return system_error_from_errno (std::format("No se pudo abrir el fichero: {}", progresos[0].path.c_str()));
  }

  for (auto progreso : progresos) {

    std::string path = progreso.path;
    size_t total_bytes_read = progreso.total_bytes_read;
    size_t total_bytes_jump = progreso.total_bytes_jump;

    std::string aux = std::format("Ruta: {} Tamaño: {} Saltos: {} \n", path, total_bytes_read, total_bytes_jump);

    std::vector<uint8_t> buffer{};

    for (auto caracter : aux) {

      buffer.emplace_back(caracter);
    }

    ssize_t bytes_write{};
    size_t bytes_total_write{};
    size_t bytes_needed_write{buffer.size()};

    while (bytes_total_write < bytes_needed_write) {
        
      bytes_write = write(fd, buffer.data() + bytes_total_write, bytes_needed_write - bytes_total_write);

      if (bytes_write == -1) {

        auto aux = system_error_from_errno(std::format("Error al escribir el fichero: {}", path));
        close(fd);
        return aux;
      }

      bytes_total_write += static_cast<size_t>(bytes_write);
    }

    bytes_write = 0;
    bytes_needed_write = 1024;
    bytes_total_write = 0;
    buffer.clear();
  }

  close(fd);
  return {};
}

std::string get_file_path(const std::string& origen, const std::string& carpeta_destino) {

  std::filesystem::path origen_aux{origen};
  std::filesystem::path destino_aux{carpeta_destino};

  destino_aux /= origen_aux.filename();

  return destino_aux.string();
}

void wait_for_signals(std::stop_token stop_token, sigset_t signal_set, std::stop_source copy_stop, const std::atomic<int>& ficheros_procesados) {

  while (!stop_token.stop_requested()) {

    siginfo_t signal_info;
    timespec timeout{.tv_sec = 0, .tv_nsec = 100'000'000};

    int signo = sigtimedwait(&signal_set, &signal_info, &timeout); // Devuelve el codigo de la señal que ha recibido el hilo
    
      if (signo == -1) {
      
        if (errno == EAGAIN || errno == EINTR){

          continue;
        }
    
          std::cerr << "Error esperando las señales." << std::endl;
        }
    
    if (signo == SIGUSR1) {

      std::cout << std::format("Ficheros ya procesados: {}", ficheros_procesados.load());
    }

    if (signo == SIGTERM) { // Cuando signo es una ctrl+c(se acaba el programa) se pide que el copy_worker termine

      copy_stop.request_stop(); //Termina -> Cierra los descriptores, las pipe() en un sitio seguro y guarda 
    }
  }
}

void copy_worker(std::vector<Progress>& progreso, std::atomic<int>& ficheros_procesados, int argc, char* argv[], std::stop_token stop_token, bool& copy_failed) {

  try {

    size_t total_bytes_read{};
    size_t total_bytes_jump{};

    for (int i{2}; i < argc; i++) {

      auto result = read_file(argv[i], total_bytes_read, total_bytes_jump, stop_token);

      if (!result.has_value()) {

        std::cerr << std::format("logresumen: error: {} {}", result.error().code().value(), result.error().what()) << std::endl; 
        copy_failed = true;
        break;
      } else {

        progreso.emplace_back(argv[i], total_bytes_read, total_bytes_jump);
        ficheros_procesados++;

        total_bytes_jump = 0;
        total_bytes_read = 0;
      }
    }

    auto result = informe_write(get_file_path("resumen.txt",argv[1]), progreso);

    if (!result.has_value()) {

      std::cerr << std::format("logresumen: error: {} {}", result.error().code().value(), result.error().what()) << std::endl; 
      copy_failed = true;
    }
  }
  
  catch (const std::system_error& e) {

    std::println(stderr, "error inesperado ({}): {}",  e.code().value(), e.what());
  }

  catch (const std::exception& e) {

    std::println(stderr, "error inesperado: {}", e.what());
  }

  copy_failed = true;
}