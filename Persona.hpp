#pragma once
#include <string>

class Persona {
    protected:
        std::string nombre;
        int id;
        std::string correo;
    public:
        // Constructor
        Persona(const int id, const std::string& nombre, const std::string& correo);

        // Getters
        int getId() const;
        std::string getNombre() const;
        std::string getCorreo() const;

        // Metodos virtuales puros
        virtual std::string getDetalles() const = 0;
        virtual std::string getRol() const = 0;

        // Metodos virtuales para permisos
        virtual bool puedeRegistrarEntrada() const{
            return false;
        }
        virtual bool puedePedirPrestamo() const{
            return false;
        }
        virtual bool puedeEnviarMantenimiento() const{
            return false;
        }
        virtual bool puedeDarDeBaja() const{
            return false;
        }

        // Metodos virtuales para registrar prestamos y devoluciones (solo para la clase derivada Estudiante)
        virtual void registrarPrestamo();
        virtual void registrarDevolucion();

        virtual ~Persona() = default;
};