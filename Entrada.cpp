#include "Entrada.hpp"
#include <string>

Entrada::Entrada(const int id, const std::string &fecha, Persona* responsable, Equipo* equipo)
    : Movimiento(id, fecha, responsable, equipo){}

std::string Entrada::getTipo() const {
    return "Entrada";
}
bool Entrada::ejecutar() {

    if (equipo == nullptr || responsable == nullptr)
    {
        mensaje = "Los campos estan vacios";
       return false;
    }
    if (!responsable->puedeRegistrarEntrada())
    {
        mensaje = "No tienes permisos de entrada";
        return false;
    }
    if (equipo->getEstado() == estadoEquipo::Prestado || equipo->getEstado() == estadoEquipo::Baja)
    {
        mensaje = "El equipo esta en un estado no valido";
        return false;
    }

    equipo->setEstado(estadoEquipo::Disponible);
    mensaje = "Cambio exitoso, equipo disponible";
    return true;
    
}