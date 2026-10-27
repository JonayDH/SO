#include <iostream>

int main(int argc, char* argv[]) {

  if (argc > 1) {

    for (int i{1}; i < argc; i++) {

      std::cout << argv[i] << std::endl;
    }

    return 0;
  }

  std::cerr << "Se necesita un argumento\n";
  return 1;
}