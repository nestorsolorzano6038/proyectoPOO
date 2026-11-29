#include "Tablet.hpp"
#include <string>
#include <iomanip>
#include <sstream>

// Constructor con inicializacion de atributos de equipo y de la clase derivada Tablet
Tablet::Tablet(const int id, const std::string &nombre, const std::string &marca, const std::string &modelo, const double precio, const double pulgadas, const std::string &sistemaOperativo, const bool incluyeLapiz)
    : Equipo(id, nombre, marca, modelo, precio), pulgadas(pulgadas), sistemaOperativo(sistemaOperativo), incluyeLapiz(incluyeLapiz) {}

// Getters propios de la clase Tablet
double Tablet::getPulgadas() const
{
    return pulgadas;
}
std::string Tablet::getSistemaOperativo() const
{
    return sistemaOperativo;
}
bool Tablet::getIncluyeLapiz() const
{
    return incluyeLapiz;
}

// Metodos sobrescritos de la clase base Equipo
std::string Tablet::getDetalles() const
{
    std::ostringstream oss;
    oss << "\nID de Tablet: " << id << "\nTablet: " << nombre << "\nMarca: " << marca << "\nModelo: " << modelo << "\nPrecio: " << std::fixed << std::setprecision(2) << precio << "\nPulgadas: " << std::fixed << std::setprecision(2) << pulgadas << "\nSistema operativo: " << sistemaOperativo << "\nIncluye lapiz: " << (incluyeLapiz ? "Si" : "No") << "\n"
        << estadoEquipoToString(estado) << "\nID No. de prestatario: " << idPersonaPrestamo;
    return oss.str();
}
std::string Tablet::getTipo() const
{
    return "Tablet";
}
int Tablet::getDiasPrestamo() const
{
    return 4;
}
