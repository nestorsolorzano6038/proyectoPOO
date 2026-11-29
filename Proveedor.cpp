#include "Proveedor.hpp"
#include <string>

Proveedor::Proveedor(const int id, const std::string& nombre, const std::string& correo, const std::string& empresa, const std::string& telefono)
    : Persona(id, nombre, correo), empresa(empresa), telefono(telefono) {}

// Metodos sobrescritos de la clase Proveedor
std::string Proveedor::getEmpresa() const {
    return empresa;
}
std::string Proveedor::getTelefono() const {
    return telefono;
}

// Metodos sobrescritos de la clase base Persona
std::string Proveedor::getDetalles() const {
    return "\nID: " + std::to_string(id) + "\nProveedor: " + nombre + "\nCorreo: " + correo + "\nEmpresa: " + empresa + "\nTelefono: " + telefono;
}
std::string Proveedor::getRol() const {
    return "\nProveedor";
}

// Metodo sobrescrito para permiso
bool Proveedor::puedeRegistrarEntrada() const {
    return true;
}