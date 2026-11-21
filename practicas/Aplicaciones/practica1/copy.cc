/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Sistemas Operativos 2026/2027
  *
  * @file copy.cc
  * @author Jonay Déniz Hernández  alu0101791623@ull.edu.es
  * @date Nov 14 2026
  * @brief Programa que copia un archivo (replica el comportamiento del comando cp)
  * @bug There are no known bugs
  * @see https://campusvirtual.ull.es/2627/ingenieriaytecnologia/pluginfile.php/9516/mod_resource/content/22/practica-cpp.pdf
  * 
  * This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License 
  * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
  *
  * This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of 
  * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
  *
  * You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>. 
  */

#include <filesystem>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <vector>
#include <system_error>
#include <format>
#include <sys/types.h>
#include <string>
#include <expected>
#include <cerrno>
#include <signal.h>

#include <iostream>

#include "funciones.h"

int protected_main(int argc, char* argv[]) {

  sigset_t sigpipe_set;

  sigemptyset(&sigpipe_set);
  sigaddset(&sigpipe_set, SIGPIPE);

  if (sigprocmask(SIG_BLOCK, &sigpipe_set, nullptr) == -1) {

    std::cerr << "copy: Error al bloquear la señal SIGPIPE." << std::endl;
    return EXIT_FAILURE;
  }


  // if (!check_argcs(argc,argv)) {

  //   std::cerr << "copy: se deben indicar los archivos ORIGEN y DESTINO." << std::endl;
  //   return EXIT_FAILURE;
  // }

  std::string source{argv[1]};
  std::string destination{argv[2]};

  if (is_directory(destination)) {

    std::filesystem::path source_aux{source};
    std::filesystem::path destination_aux{destination};
    
    destination_aux = destination_aux / source_aux.filename();

    destination = destination_aux.string();
  }

  if (is_same_file(source, destination)) {

    std::cerr << "copy: ORIGEN y DESTINO son el mismo archivo." << std::endl;
    return EXIT_FAILURE;
  }

  auto result = copy_file(source, destination);

  if (!result.has_value()) {

    std::cerr << "copy: " << result.error().what() << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

int main(int argc, char* argv[]) {

  try {

    return protected_main(argc, argv);
  }

  catch (const std::system_error& e) {

    std::cerr << std::format("copy: error inesperado ({}): {}", e.code().value(), e.what()) << std::endl;
  }

  catch (const std::exception& e) {

    std::cerr << std::format("copy: error inesperado: {}", e.what()) << std::endl;
  }

  return EXIT_FAILURE;
}