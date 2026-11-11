#include <iostream>
#include <filesystem>

#include "funciones.h"

int main(int argc, char* argv[]) {

  if (!ComprobarArgumentos(argc,argv)) {

    std::cerr << "Error: argumentos inválidos" << std::endl;
    return 1;
  }

  std::string origen{argv[1]};
  std::string destino{argv[2]};

  std::string ruta_final{};

  std::cout << origen << std::endl;
  std::cout << destino << std::endl;

  if (EsDirectorio(destino)) {

    std::filesystem::path origen_aux{origen};
    std::filesystem::path destino_aux{destino};
    
    destino_aux = destino_aux / origen_aux.filename();

    ruta_final = destino_aux.string();
  }

  if (EsMismoArchivo(origen, destino)) {

    std::cerr << "Error: el origen y el destino son los mismos" << std::endl;
  }

  auto result = copy_file(origen, destino);

  // if (TieneError(result)) {

  //   std::cerr << "Error al copiar el archivo: " << result.error << std::endl;
  // }
}