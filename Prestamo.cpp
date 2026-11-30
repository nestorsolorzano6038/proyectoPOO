#include "Prestamo.hpp"
#include <string>

// Constructor con para metros de Prestamo
Prestamo::Prestamo(const int id, const std::string &fecha, Persona *responsable, Equipo *equipo)
    : Movimiento(id, fecha, responsable, equipo) {}

// Devuelve el tipo de movimiento
std::string Prestamo::getTipo() const
{
    return "Prestamo";
}

// Contiene las verificaciones para asegurar el funcionamiento de este movimiento
bool Prestamo::ejecutar()
{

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

    // Despues de pasar las verificaciones se hacen los camdios de estado y se devuelve un mensaje
    equipo->setEstado(estadoEquipo::Prestado);
    equipo->setIdPersonaPrestamo(responsable->getId());
    responsable->registrarPrestamo();
    mensaje = "Cambio exitoso, el equipo fue prestado";
    return true;
}