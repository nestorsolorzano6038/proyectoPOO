#pragma once
#include "EstadoEquipo.hpp"
#include <string>

class Equipo {
protected:
    // Atributos
    int  id;
    std::string nombre;
    std::string marca;
    std::string modelo;
    double precio;
    estadoEquipo estado;
    int idPersonaPrestamo;

    public:
    // Constructor
    Equipo(const int id,const std::string& nombre, const std::string& marca, const std::string& modelo, const double precio);
     
        //getters
        int getId() const;
        std::string getNombre() const;
        std::string getMarca() const;
        std::string getModelo() const;
        double getPrecio() const;
        estadoEquipo getEstado() const;
        int getIdPersonaPrestamo() const;

        //setters
        void setEstado(estadoEquipo nuevoEstado);
        void setIdPersonaPrestamo(int idPersona);

        //metodos virtuales puros
        virtual std::string getDetalles() const = 0; 
        virtual std::string getTipo() const = 0;
        virtual int getDiasPrestamo() const = 0;
        
        // Metodo para verificar si el equipo esta disponible
        bool estaDisponible() const;

    virtual ~Equipo() = default;
};
