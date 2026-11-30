#include "Movimiento.hpp"
#include <string>
#include <sstream>

// Constructor con para metros
Movimiento::Movimiento(const int id, const std::string &fecha, Persona *responsable, Equipo *equipo)
    : id(id), fecha(fecha), mensaje(""), responsable(responsable), equipo(equipo) {}

// Returns de los Getters
int Movimiento::getId() const
{
    return id;
}
std::string Movimiento::getFecha() const
{
    return fecha;
}
std::string Movimiento::getMensaje() const
{
    return mensaje;
}
Persona *Movimiento::getResponsable() const
{
    return responsable;
}
Equipo *Movimiento::getEquipo() const
{
    return equipo;
}

// Estructura de getDetalles
std::string Movimiento::getDetalles() const
{

    std::ostringstream oss;
    oss << "Tipo: " << getTipo() << "\nFecha: " << fecha << "\nResponsable: " << ((responsable != nullptr) ? responsable->getNombre() : "Sin asignar") << "\nEquipo: " << ((equipo != nullptr) ? equipo->getNombre() : "Sin asignar");
    if (!mensaje.empty())
    {
        oss << "\nMensaje: " << mensaje;
    }
    return oss.str();
}