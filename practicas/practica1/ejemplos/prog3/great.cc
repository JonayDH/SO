#include <iostream>
#include <string>

int main() {

  std::string cadena{};

  while (std::cin) {

    std::getline(std::cin, cadena);
    
    if (!cadena.empty()) {

      std::cout << "Great " << cadena << std::endl; 
    }
  }
  
  return 0;
}