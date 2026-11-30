#pragma once
#include "Movimiento.hpp"

class Baja : public Movimiento{
    private:
    std::string motivo;

    public:
    // Constructor 
    Baja(const int id, const std::string& fecha, Persona* responsable, Equipo* equipo, const std::string& motivo);

    // Usados para expresar en el texto el motivo de baja
    std::string getMotivo() const;
    std::string getDetalles() const override;

    // Redefinir los metodos virtuales
    std::string getTipo() const override;
    bool ejecutar() override;

};