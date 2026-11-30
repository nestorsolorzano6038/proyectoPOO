#include "Computadora.hpp"
#include <string>
#include <iomanip>
#include <sstream>

// Constructor con inicializacion de atributos de equipo y de la clase derivada Computadora
Computadora::Computadora(const int id, const std::string &nombre, const std::string &marca, const std::string &modelo, const double precio, const std::string &procesador, const int ram, const int almacenamiento)
    : Equipo(id, nombre, marca, modelo, precio), procesador(procesador), ram(ram), almacenamiento(almacenamiento) {}

// Getters propios de la clase Computadora
std::string Computadora::getProcesador() const
{
    return procesador;
}
int Computadora::getRam() const
{
    return ram;
}
int Computadora::getAlmacenamiento() const
{
    return almacenamiento;
}

// Metodos sobrescritos de la clase base Equipo
std::string Computadora::getDetalles() const
{
    std::ostringstream oss;
    oss << "\nID de computadora: " << id << "\nComputadora: " << nombre << "\nMarca: " << marca << "\nModelo: " << modelo << "\nPrecio: " << std::fixed << std::setprecision(2) << precio << "\nProcesador: " << procesador << "\nRAM: " << ram << "GB\nAlmacenamiento: " << almacenamiento << "GB\n"
        << estadoEquipoToString(estado) << "\nID No. de prestatario: " << idPersonaPrestamo;
    return oss.str();
}
std::string Computadora::getTipo() const
{
    return "Computadora";
}
int Computadora::getDiasPrestamo() const
{
    return 7;
}