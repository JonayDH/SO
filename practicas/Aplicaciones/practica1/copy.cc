#include <iostream>

#include "funciones.h"

int main(int argc, char* argv[]) {

  if (!ComprobarArgumentos(argc,argv)) {

    std::cerr << "Error: argumentos inválidos" << std::endl;
    return 1;
  }

  std::string origen{argv[1]};
  std::string destino{argv[2]};

  if (EsDirectorio(destino)) {

    // destino = destino / filename(origen)
  }

  if (EsMismoArchivo(origen, destino)) {

    std::cerr << "Error: el origen y el destino son los mismos" << std::endl;
  }

  auto result = CopyFile(origen, destino);

  if (TieneError(result)) {

    std::cerr << "Error al copiar el archivo: " << result.error << std::endl;
  }
}