#pragma once
#include "Equipo.hpp"

class Computadora : public Equipo {
private:
   std::string procesador;
    int ram;
    int almacenamiento;

    public:
   
    // Constructor
    Computadora(const int id, const std::string& nombre, const std::string& marca, const std::string& modelo, const double precio, const std::string& procesador, const int ram, const int almacenamiento);

    // Getters
    std::string getProcesador() const;
    int getRam() const;
    int getAlmacenamiento() const;

    //metodos sobrescritos de la clase base Equipo
    std::string getDetalles() const override;
    std::string getTipo() const override;
    int getDiasPrestamo() const override;

};