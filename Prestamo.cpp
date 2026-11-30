#include "Prestamo.hpp"
#include <string>

Prestamo::Prestamo(const int id, const std::string &fecha, Persona* responsable, Equipo* equipo)
    : Movimiento(id, fecha, responsable, equipo){}

std::string Prestamo::getTipo() const {
    return "Prestamo";
}
bool Prestamo::ejecutar() {

    if (equipo == nullptr || responsable == nullptr)
    {
        mensaje = "Los campos estan vacios";
       return false;
    }
    if (!responsable->puedePedirPrestamo())
    {
        mensaje = "No te podemos prestar equipos";
        return false;
    }
    if (equipo->getEstado() != estadoEquipo::Disponible)
    {
        mensaje = "El equipo esta en un estado no valido y no puede ser prestado";
        return false;
    }

    equipo->setEstado(estadoEquipo::Prestado);
    equipo->setIdPersonaPrestamo(responsable->getId());
    responsable->registrarPrestamo();
    mensaje = "Cambio exitoso, el equipo fue prestado";
    return true;
    
}