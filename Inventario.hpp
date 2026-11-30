#pragma once
#include "Persona.hpp"
#include "Equipo.hpp"
#include "Movimiento.hpp"
#include <vector>

class Inventario {
    private:
        std::vector<Persona*> personas;
        std::vector<Equipo*> equipos;
        std::vector<Movimiento*> historial;
 
        int siguienteIdPersona;
        int siguienteIdEquipo;
        int siguienteIdMovimiento;
    public:
        Inventario();

        const std::vector<Equipo*>& getEquipos() const;
        const std::vector<Persona*>& getPersonas() const;
        const std::vector<Movimiento*>& getHistorial() const;

        int nuevoIdEquipo();
        int nuevoIdPersona();
        int nuevoIdMovimiento();
        void agregarEquipo(Equipo* equipo);
        void agregarPersona(Persona* persona);
        Equipo* buscarEquipo(int id) const;
        Persona* buscarPersona(int id)const;
        bool registrarMovimiento(Movimiento* movimientos);

    ~Inventario();
};