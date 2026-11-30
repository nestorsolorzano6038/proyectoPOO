#include "Entrada.hpp"
#include <string>

// Constructor con para metros de Entrada
Entrada::Entrada(const int id, const std::string &fecha, Persona *responsable, Equipo *equipo)
    : Movimiento(id, fecha, responsable, equipo) {}

// Devuelve el tipo de movimiento
std::string Entrada::getTipo() const
{
    return "Entrada";
}

// Contiene las verificaciones para asegurar el funcionamiento de este movimiento
bool Entrada::ejecutar()
{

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

    // Despues de pasar las verificaciones se hacen los camdios de estado y se devuelve un mensaje
    equipo->setEstado(estadoEquipo::Disponible);
    mensaje = "Cambio exitoso, equipo disponible";
    return true;
}