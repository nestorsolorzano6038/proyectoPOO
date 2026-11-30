#include "Inventario.hpp"
#include <string>

Inventario::Inventario() : siguienteIdPersona(1), siguienteIdEquipo(1), siguienteIdMovimiento(1) {}

const std::vector<Equipo *> &Inventario::getEquipos() const
{
    return equipos;
}
const std::vector<Persona *> &Inventario::getPersonas() const
{
    return personas;
}
const std::vector<Movimiento *> &Inventario::getHistorial() const
{
    return historial;
}

int Inventario::nuevoIdEquipo()
{
    return siguienteIdEquipo++;
}
int Inventario::nuevoIdPersona()
{
    return siguienteIdPersona++;
}
int Inventario::nuevoIdMovimiento()
{
    return siguienteIdMovimiento++;
}

void Inventario::agregarEquipo(Equipo *equipo)
{
    if (equipo == nullptr)
    {
        return;
    }
    equipos.push_back(equipo);
}
void Inventario::agregarPersona(Persona *persona)
{
    if (persona == nullptr)
    {
        return;
    }
    personas.push_back(persona);
}

Equipo *Inventario::buscarEquipo(int id) const
{
    for (Equipo *e : equipos)
    {
        if (e->getId() == id)
        {
            return e;
        }
    }
    return nullptr;
}
Persona *Inventario::buscarPersona(int id) const
{
    for (Persona *p : personas)
    {
        if (p->getId() == id)
        {
            return p;
        }
    }
    return nullptr;
}

bool Inventario::registrarMovimiento(Movimiento *movimientos)
{
    if (movimientos == nullptr)
    {
        return false;
    }

    bool seEjecuto = movimientos->ejecutar();
    historial.push_back(movimientos);
    return seEjecuto;
}

Inventario::~Inventario()
{
    for (Movimiento *m : historial)
    {
        delete m;
    }
    historial.clear();

    for (Equipo *e : equipos)
    {
        delete e;
    }
    equipos.clear();

    for (Persona *p : personas)
    {
        delete p;
    }
    personas.clear();
}
