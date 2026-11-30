#pragma once
#include "Equipo.hpp"
#include "Persona.hpp"
#include <string>

class Movimiento {
    protected:
        int id;
        std::string fecha;
        std::string mensaje;
        Persona* responsable;
        Equipo* equipo;
    
    public:
        // Constructor
        Movimiento(const int id, const std::string& fecha, Persona* responsable, Equipo* equipo);

        // Getters
        int getId() const;
        std::string getFecha() const;
        std::string getMensaje() const;
        Persona* getResponsable() const;
        Equipo* getEquipo() const;
      
        //Metodos virtuales puros
        virtual std::string getTipo() const = 0;
        virtual bool ejecutar() = 0;
        
       
        // Declaracion de getDetalles
        virtual std::string getDetalles() const;
     

        //Destructor
        virtual ~Movimiento() = default;
};