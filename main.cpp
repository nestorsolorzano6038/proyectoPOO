#include "Computadora.hpp"
#include <iostream>

int main() {
    
    Equipo* comp = new Computadora(10, "Laptop 1", "Lenovo", "Legion 5 Pro", 27999.99, "Intel Core i7 ultra", 16, 1024);
    
   std::cout << comp->getDetalles() << std::endl;
   
    delete comp;
    comp = nullptr;

    return 0;
}