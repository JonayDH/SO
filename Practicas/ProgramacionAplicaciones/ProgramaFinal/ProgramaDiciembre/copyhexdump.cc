#include <iostream>
#include <string>
#include <thread>
#include <sys/wait.h>
#include <signal.h>
#include <format>

#include "funciones.h"

int main(int argc, char* argv[]) {

  // 1.a
  if (argc != 3) {

    std::cerr << "Número de argumentos incorrecto." << std::endl;
    return EXIT_FAILURE;
  }
  
  std::string src_path{argv[1]};
  std::string dest_path{argv[2]};
  std::string dest_aux = dest_path + ".hex";

  if (file_exists(dest_aux)) {

    std::cerr << std::format("El fichero {} ya existe, borrelo antes de volver a ejecutar el programa.", dest_aux) << std::endl;
    return EXIT_FAILURE;
  }

  std::atomic<bool> elf_flag{false};
  int copy_error{};
  std::stop_source stop_source{};
  std::stop_token stop_token = stop_source.get_token();

  copy_file(src_path, dest_aux, elf_flag, stop_token);

  std::jthread signal_thread(wait_for_signals, std::cref(elf_flag), stop_source);

  {
    std::jthread copy_strings(copy_hexdump, src_path, dest_path, std::ref(elf_flag), std::ref(copy_error), stop_token);
  }

  return copy_error;
}
