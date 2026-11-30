#pragma once
#include "Persona.hpp"

class Proveedor : public Persona {
    private:
        std::string empresa;
        std::string telefono;

    public:
        // Constructor
        Proveedor(const int id, const std::string& nombre, const std::string& correo, const std::string& empresa, const std::string& telefono);

        // Getter 
        std::string getEmpresa() const;
        std::string getTelefono() const;

        // Metodos sobrescritos de la clase base Persona
        std::string getDetalles() const override;
        std::string getRol() const override;
        
        // Metodo sobrescrito para permiso
        bool puedeRegistrarEntrada() const override;
};