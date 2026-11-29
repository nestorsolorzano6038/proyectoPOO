#pragma once
#include "Persona.hpp"

class Estudiante : public Persona {
    private:
        std::string codigoMatricula;
        std::string carrera;
        int prestamosActivos;
        int limitePrestamos;

    public:
        // Constructor
        Estudiante(const int id, const std::string& nombre, const std::string& correo, const std::string& codigoMatricula, const std::string& carrera);

        // Getters
        std::string getCodigoMatricula() const;
        std::string getCarrera() const;
        int getPrestamosActivos() const;
        int getLimitePrestamos() const;

        // Metodos sobrescritos de la clase base Persona
        std::string getDetalles() const override;
        std::string getRol() const override;

        // Metodos sobrescritos para permisos
        bool puedePedirPrestamo() const override;

        // Setters para actualizar prestamos activos
        void registrarPrestamo() override; 
        void registrarDevolucion() override;
};