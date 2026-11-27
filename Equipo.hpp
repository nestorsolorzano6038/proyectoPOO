#pragma once
#include <string>
#include "EstadoEquipo.hpp"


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
   Equipo(const int id,const std::string& nombre, const std::string& marca, const std::string& modelo, const double precio)
        : id(id), nombre(nombre), marca(marca), modelo(modelo), precio(precio), estado(estadoEquipo::Disponible), idPersonaPrestamo(-1){}

        //getters
        int getId() const {return id;}
        std::string getNombre() const {return nombre;}
        std::string getMarca() const {return marca;}
        std::string getModelo() const {return modelo;}
        double getPrecio() const {return precio;}
        estadoEquipo getEstado() const {return estado;}
        int getIdPersonaPrestamo() const {return idPersonaPrestamo;}

        //setters
        void setEstado(estadoEquipo nuevoEstado) {estado = nuevoEstado;}
        void setIdPersonaPrestamo(int idPersona) {idPersonaPrestamo = idPersona;}

        //metodos virtuales puros
        virtual std::string getDetalles() const = 0; 
        virtual std::string getTipo() const = 0;
        virtual int getDiasPrestamo() const = 0;
        
        bool estaDisponible() const {return estado == estadoEquipo::Disponible;};

    virtual ~Equipo() = default;
};