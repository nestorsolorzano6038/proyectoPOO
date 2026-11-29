#include "Persona.hpp"
#include <string>

// Constructor con inicializacion de atributos
Persona::Persona(const int id, const std::string& nombre, const std::string& correo) 
    : id(id), nombre(nombre), correo(correo) {}

// Getters con return
int Persona::getId() const {
    return id;
}
std::string Persona::getNombre() const {
    return nombre;
}
std::string Persona::getCorreo() const {
    return correo;
}

// Cuerpo de los metodos virtuales para registrar prestamos y devoluciones
void Persona::registrarPrestamo() {
    // Implementación específica para registrar un préstamo
}
void Persona::registrarDevolucion() {
    // Implementación específica para registrar una devolución
}