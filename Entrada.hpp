#pragma once
#include "Movimiento.hpp"

class Entrada : public Movimiento{
    public:
    // Constructor 
    Entrada(const int id, const std::string& fecha, Persona* responsable, Equipo* equipo);

    // Redefinir los metodos virtuales
    std::string getTipo() const override;
    bool ejecutar() override;

};