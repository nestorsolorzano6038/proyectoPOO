#include "Devolucion.hpp"
#include <string>

// Constructor con para metros de Devolucion
Devolucion::Devolucion(const int id, const std::string &fecha, Persona *responsable, Equipo *equipo)
    : Movimiento(id, fecha, responsable, equipo) {}

// Devuelve el tipo de movimiento
std::string Devolucion::getTipo() const
{
    return "Devolucion";
}
// Contiene las verificaciones para asegurar el funcionamiento de este movimiento
bool Devolucion::ejecutar()
{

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

    // Despues de pasar las verificaciones se hacen los camdios de estado y se devuelve un mensaje
    equipo->setEstado(estadoEquipo::Disponible);
    equipo->setIdPersonaPrestamo(-1);
    responsable->registrarDevolucion();
    mensaje = "Cambio exitoso, equipo disponible";
    return true;
}