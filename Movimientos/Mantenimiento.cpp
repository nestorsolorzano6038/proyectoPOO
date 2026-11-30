#include "Mantenimiento.hpp"
#include <string>

// Constructor con para metros de Mantenimiento
Mantenimiento::Mantenimiento(const int id, const std::string &fecha, Persona *responsable, Equipo *equipo, const std::string &descripcion)
    : Movimiento(id, fecha, responsable, equipo), descripcion(descripcion) {}

// Devuelve una descripcion del problema para los tecnicos
std::string Mantenimiento::getDescripcion() const
{
    return descripcion;
}
// Devuelve el tipo de movimiento
std::string Mantenimiento::getTipo() const
{
    return "Mantenimiento";
}

// Contiene las verificaciones para asegurar el funcionamiento de este movimiento
bool Mantenimiento::ejecutar()
{

    if (equipo == nullptr || responsable == nullptr)
    {
        mensaje = "Los campos estan vacios";
        return false;
    }
    if (!responsable->puedeEnviarMantenimiento())
    {
        mensaje = "No tiene permisos de enviar a mantenimiento";
        return false;
    }
    if (equipo->getEstado() != estadoEquipo::Disponible)
    {
        mensaje = "El equipo ya esta en mantenimiento o fue prestado o dado de baja";
        return false;
    }

    // Despues de pasar las verificaciones se hacen los camdios de estado y se devuelve un mensaje
    equipo->setEstado(estadoEquipo::EnMantenimiento);
    mensaje = "Cambio exitoso, el equipo fue asignado en mantenimiento";
    return true;
}

// Usamos la version de getDetalles de la clase padre e incluimos la descripcion unica de Mantenimiento
std::string Mantenimiento::getDetalles() const
{
    return Movimiento::getDetalles() + "\nDescripcion: " + descripcion;
}