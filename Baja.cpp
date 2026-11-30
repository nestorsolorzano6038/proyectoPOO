#include "Baja.hpp"
#include <string>

// Constructor con para metros de Baja
Baja::Baja(const int id, const std::string &fecha, Persona *responsable, Equipo *equipo, const std::string &motivo)
    : Movimiento(id, fecha, responsable, equipo), motivo(motivo) {}

// Devuelve el motivo de la baja
std::string Baja::getMotivo() const
{
    return motivo;
}
// Devuelve el tipo de movimiento
std::string Baja::getTipo() const
{
    return "Baja";
}

// Contiene las verificaciones para asegurar el funcionamiento de este movimiento
bool Baja::ejecutar()
{

    if (equipo == nullptr || responsable == nullptr)
    {
        mensaje = "Los campos estan vacios";
        return false;
    }
    if (!responsable->puedeDarDeBaja())
    {
        mensaje = "No tienes permisos para dar de baja";
        return false;
    }
    if (equipo->getEstado() == estadoEquipo::Prestado || equipo->getEstado() == estadoEquipo::Baja)
    {
        mensaje = "No se pudo completar la accion, el equipo ya fue dado de baja o fue prestado";
        return false;
    }

    // Despues de pasar las verificaciones se hacen los camdios de estado y se devuelve un mensaje
    equipo->setEstado(estadoEquipo::Baja);
    mensaje = "Cambio exitoso, el equipo fue dado de baja";
    return true;
}

// Usamos la version de getDetalles de la clase padre e inclui el motivo de baja
std::string Baja::getDetalles() const
{
    return Movimiento::getDetalles() + "\nMotivo de la baja: " + motivo;
}