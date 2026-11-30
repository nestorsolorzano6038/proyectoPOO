#pragma once
#include "Movimiento.hpp"

class Devolucion : public Movimiento{
    public:
    // Constructor 
    Devolucion(const int id, const std::string& fecha, Persona* responsable, Equipo* equipo);

    // Redefinir los metodos virtuales
    std::string getTipo() const override;
    bool ejecutar() override;

};