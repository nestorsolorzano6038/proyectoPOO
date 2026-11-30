#pragma once
#include "Persona.hpp"
#include "Equipo.hpp"
#include "Movimiento.hpp"
#include <vector>

class Inventario {
    private:
        // Crea los vectores de cada clase
        std::vector<Persona*> personas;
        std::vector<Equipo*> equipos;
        std::vector<Movimiento*> historial;

        // Contador para asignar ID a los objetos
        int siguienteIdPersona;
        int siguienteIdEquipo;
        int siguienteIdMovimiento;
    public:
        // El constructor esta vacio ya que los vectores empiezan vacios y los contadores tiene valores definidos
        Inventario();

        // Getters para acceder a cada vector
        const std::vector<Equipo*>& getEquipos() const;
        const std::vector<Persona*>& getPersonas() const;
        const std::vector<Movimiento*>& getHistorial() const;

        // Metodos para modificar los IDs de los objetos segun se agregan
        int nuevoIdEquipo();
        int nuevoIdPersona();
        int nuevoIdMovimiento();

        // Metodos para guardar los objetos en los vectores
        void agregarEquipo(Equipo* equipo);
        void agregarPersona(Persona* persona);

        // Metodos que leen el vector para delvolver los objetos que se busquen
        Equipo* buscarEquipo(int id) const;
        Persona* buscarPersona(int id)const;

        // Metodo que crea un historial de movimientos
        bool registrarMovimiento(Movimiento* movimientos);

    ~Inventario();
};