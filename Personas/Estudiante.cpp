#include "Estudiante.hpp"
#include <string>

// Constructor con inicializacion de atributos de la clase base Persona y de la clase derivada Estudiante
Estudiante::Estudiante(const int id, const std::string &nombre, const std::string &correo, const std::string &codigoMatricula, const std::string &carrera)
    : Persona(id, nombre, correo), codigoMatricula(codigoMatricula), carrera(carrera), prestamosActivos(0), limitePrestamos(3) {}

// Getters propios de la clase Estudiante
std::string Estudiante::getCodigoMatricula() const
{
    return codigoMatricula;
}
std::string Estudiante::getCarrera() const
{
    return carrera;
}
int Estudiante::getPrestamosActivos() const
{
    return prestamosActivos;
}
int Estudiante::getLimitePrestamos() const
{
    return limitePrestamos;
}

// Metodos sobrescritos de la clase base Persona
std::string Estudiante::getDetalles() const
{
    return "\nID: " + std::to_string(id) + "\nNombre: " + nombre + "\nCorreo: " + correo + "\nCodigo de Matricula: " + codigoMatricula + "\nCarrera: " + carrera + "\nPrestamos Activos: " + std::to_string(prestamosActivos) + "\nLimite de Prestamos: " + std::to_string(limitePrestamos);
}
std::string Estudiante::getRol() const
{
    return "Estudiante";
}

// Metodos sobrescritos para permisos
bool Estudiante::puedePedirPrestamo() const
{
    return prestamosActivos < limitePrestamos;
}

// Setters para actualizar prestamos activos
void Estudiante::registrarPrestamo()
{
    if (puedePedirPrestamo())
    {
        prestamosActivos++;
    }
}
void Estudiante::registrarDevolucion()
{
    if (prestamosActivos > 0)
    {
        prestamosActivos--;
    }
}