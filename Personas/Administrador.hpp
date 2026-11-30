#pragma once
#include "Persona.hpp"

class Administrador : public Persona {
    private:
        std::string puesto;

    public:
        // Constructor
        Administrador(const int id, const std::string& nombre, const std::string& correo, const std::string& puesto);

       // Getter 
        std::string getPuesto() const;

        // Metodos sobrescritos de la clase base Persona
        std::string getDetalles() const override;
        std::string getRol() const override;
        
        // Metodos sobrescritos para permisos
        bool puedeRegistrarEntrada() const override;
        bool puedeEnviarMantenimiento() const override;
        bool puedeDarDeBaja() const override;
};