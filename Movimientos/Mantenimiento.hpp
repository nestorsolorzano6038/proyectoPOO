#pragma once
#include "Movimiento.hpp"

class Mantenimiento : public Movimiento {
    private:
    std::string descripcion;

    public:
    // Constructor 
    Mantenimiento(const int id, const std::string& fecha, Persona* responsable, Equipo* equipo, const std::string& descripcion);

    // Usados para expresar en texto el mantenimiento
    std::string getDescripcion() const;
    std::string getDetalles() const override;

    // Redefinir los metodos virtuales
    std::string getTipo() const override;
    bool ejecutar() override;
};