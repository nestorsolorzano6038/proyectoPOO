#include "Administrador.hpp"
#include <string>

// Constructor con inicializacion de atributos de la clase base Persona y del atributo propio puesto
Administrador::Administrador(const int id, const std::string &nombre, const std::string &correo, const std::string &puesto)
    : Persona(id, nombre, correo), puesto(puesto) {}

// Getter del atributo propio puesto
std::string Administrador::getPuesto() const
{
    return puesto;
}

// Metodos sobrescritos de la clase base Persona
std::string Administrador::getDetalles() const
{
    return "\nID: " + std::to_string(id) + "\nNombre: " + nombre + "\nCorreo: " + correo + "\nPuesto: " + puesto;
}
std::string Administrador::getRol() const
{
    return "Administrador";
}

// Metodos sobrescritos para permisos
bool Administrador::puedeRegistrarEntrada() const
{
    return true;
}
bool Administrador::puedeEnviarMantenimiento() const
{
    return true;
}
bool Administrador::puedeDarDeBaja() const
{
    return true;
}