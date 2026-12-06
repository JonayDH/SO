#include <string>
#include <expected>
#include <iostream>
#include <filesystem>

#include "funciones.h"

int main(int argc, char* argv[]) {

  std::string source = argv[1];
  std::string destino = argv[2];

  if (IsDirectory(destino)) {

    std::filesystem::path source_aux{source};
    std::filesystem::path destino_aux{destino};

    destino_aux /= source_aux.filename();

    destino = destino_aux.string();
  }
  
  if (IsSameFile(source, destino)) {

    std::cerr << "Source y dest son el mismo fichero." << std::endl;
    return EXIT_FAILURE;
  }

  auto res = Copy(source, destino);

  if (!res.has_value()) {

    std::cerr << "copy: " << res.error().what() << std::endl;
    return EXIT_FAILURE;
  } else {

    return EXIT_SUCCESS;
  }
}