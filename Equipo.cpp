#include "Equipo.hpp"
#include <string>

// Contructor con inicializacion de atributos
Equipo::Equipo(const int id, const std::string &nombre, const std::string &marca, const std::string &modelo, const double precio)
    : id(id), nombre(nombre), marca(marca), modelo(modelo), precio(precio), estado(estadoEquipo::Disponible), idPersonaPrestamo(-1) {}


// getters con return
int Equipo::getId() const {
    return id;
}
std::string Equipo::getNombre() const {
    return nombre;
}
std::string Equipo::getMarca() const {
    return marca;
}
std::string Equipo::getModelo() const {
    return modelo;
}
double Equipo::getPrecio() const {
    return precio;
}
estadoEquipo Equipo::getEstado() const {
    return estado;
}
int Equipo::getIdPersonaPrestamo() const {
    return idPersonaPrestamo;
}


// setters con asignacion
//idPersonaPrestamo es -1 cuando el equipo no esta prestado, y se asigna el id de la persona cuando se presta
void Equipo::setEstado(estadoEquipo nuevoEstado) {
    estado = nuevoEstado;
}
void Equipo::setIdPersonaPrestamo(int idPersona) {
    idPersonaPrestamo = idPersona;
}


// Metodo para verificar si el equipo esta disponible
bool Equipo::estaDisponible() const {
    return estado == estadoEquipo::Disponible;

}