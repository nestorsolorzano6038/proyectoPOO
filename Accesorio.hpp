#pragma once
#include "Equipo.hpp"

class Accesorio : public Equipo {
private:
    std::string accesorioTipo;
    std::string compatibleCon;

public:

    // Constructor
    Accesorio(const int id, const std::string& nombre, const std::string& marca, const std::string& modelo, const double precio, const std::string& accesorioTipo, const std::string& compatibleCon);

    // Getters
    std::string getAccesorioTipo() const;
    std::string getCompatibleCon() const;

    // metodos sobrescritos de la clase base Equipo
    std::string getDetalles() const override;
    std::string getTipo() const override;
    int getDiasPrestamo() const override;

};
