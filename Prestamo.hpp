#pragma once
#include "Movimiento.hpp"

class Prestamo : public Movimiento{
    public:
    // Constructor 
    Prestamo(const int id, const std::string& fecha, Persona* responsable, Equipo* equipo);

    // Redefinir los metodos virtuales
    std::string getTipo() const override;
    bool ejecutar() override;

};