#include <iostream>
#include "EstadoEquipo.hpp"


int main() {
    std::cout << estadoEquipoToString(estadoEquipo::Disponible) << std::endl;
    std::cout << estadoEquipoToString(estadoEquipo::Prestado) << std::endl;
    std::cout << estadoEquipoToString(estadoEquipo::Baja) << std::endl;
    std::cout << estadoEquipoToString(estadoEquipo::EnMantenimiento) << std::endl;
    return 0;
}