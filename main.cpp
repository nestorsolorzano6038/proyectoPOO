#include "Computadora.hpp"
#include "Accesorio.hpp"
#include "Tablet.hpp"
#include "Administrador.hpp"
#include "Proveedor.hpp"
#include <iostream>
#include <vector>

int main() {
    std::vector<Persona*> personas;

    personas.push_back(new Administrador(1, "Juan Perez", "juan.perez@company.com", "Gerente"));
    personas.push_back(new Proveedor(2, "Maria Lopez", "maria.lopez@company.com", "Tech Solutions", "555-1234"));

    for (const auto& persona : personas) {
        std::cout << persona->getDetalles() << std::endl;
        std::cout << "Rol: " << persona->getRol() << std::endl;
        std::cout << "-------------------------" << std::endl;
    }

    std::vector<Equipo*> inventario;

    inventario.push_back(new Computadora(1, "Laptop", "Lenovo", "Legion 5 Pro", 29999.99, "Intel i7 Ultra", 32, 1024));
    inventario.push_back(new Accesorio(2, "Mouse", "Logitech", "G502", 1499.99, "Gaming Mouse", "PC"));
    inventario.push_back(new Tablet(3, "Tablet", "Samsung", "Galaxy Tab S8", 1599.99, 14.9, "One UI", true));

    for (const auto& equipo : inventario) {
        std::cout << equipo->getDetalles() << std::endl;
        std::cout << "Tipo: " << equipo->getTipo() << std::endl;
        std::cout << "Dias de prestamo: " << equipo->getDiasPrestamo() << std::endl;
        std::cout << "Disponible: " << (equipo->estaDisponible() ? "Si" : "No") << std::endl;
        std::cout << "-------------------------" << std::endl;
    }

    for (Equipo* equipo : inventario) {
        delete equipo;
    }
    inventario.clear();

     for (Persona* persona : personas) {
        delete persona;
    }
    personas.clear();

    return 0;
}