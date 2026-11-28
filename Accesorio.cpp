#include "Accesorio.hpp"
#include <string>
#include <iomanip>
#include <sstream>

// Constructor con inicializacion de atributos de equipo y de la clase derivada Accesorio
Accesorio::Accesorio(const int id, const std::string &nombre, const std::string &marca, const std::string &modelo, const double precio, const std::string &accesorioTipo, const std::string &compatibleCon)
    : Equipo(id, nombre, marca, modelo, precio), accesorioTipo(accesorioTipo), compatibleCon(compatibleCon) {}

// Getters propios de la clase Accesorio
std::string Accesorio::getAccesorioTipo() const
{
    return accesorioTipo;
}
std::string Accesorio::getCompatibleCon() const
{
    return compatibleCon;
}

// Metodos sobrescritos de la clase base Equipo
std::string Accesorio::getDetalles() const
{
    std::ostringstream oss;
    oss << "\nID de accesorio: " << id << "\nAccesorio: " << nombre << "\nMarca: " << marca << "\nModelo: " << modelo << "\nPrecio: " << std::fixed << std::setprecision(2) << precio << "\nTipo: " << accesorioTipo << "\nCompatible con: " << compatibleCon << "\n"
        << estadoEquipoToString(estado) << "\nID No. de prestatario: " << idPersonaPrestamo;
    return oss.str();
}
std::string Accesorio::getTipo() const
{
    return "Accesorio";
}
int Accesorio::getDiasPrestamo() const
{
    return 2;
}