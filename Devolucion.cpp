#include "Devolucion.hpp"
#include <string>

Devolucion::Devolucion(const int id, const std::string &fecha, Persona* responsable, Equipo* equipo)
    : Movimiento(id, fecha, responsable, equipo){}

std::string Devolucion::getTipo() const {
    return "Devolucion";
}
bool Devolucion::ejecutar() {

    if (equipo == nullptr || responsable == nullptr)
    {
        mensaje = "Los campos estan vacios";
       return false;
    }
    if (equipo->getEstado() != estadoEquipo::Prestado)
    {
        mensaje = "No se puede devolver un equipo no prestado";
        return false;
    }
    if (equipo->getIdPersonaPrestamo() != responsable->getId())
    {
        mensaje = "El equipo no le corresponde a esa persona";
        return false;
    }

    equipo->setEstado(estadoEquipo::Disponible);
    equipo->setIdPersonaPrestamo(-1);
    responsable->registrarDevolucion();
    mensaje = "Cambio exitoso, equipo disponible";
    return true;
    
}