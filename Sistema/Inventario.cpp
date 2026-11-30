#include "Inventario.hpp"
#include <string>

// Constructor vacio solo para deginir la variable de sifuienteIdPersona
Inventario::Inventario() : siguienteIdPersona(1), siguienteIdEquipo(1), siguienteIdMovimiento(1) {}

// Acceden a cada vector y devuelven sus datos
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

// Modifica el ID que se asignara al siguiente objeto que se cree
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

// Verifica que no pasen vectores vacios y posteriormente guarda el objeto en la lista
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

// Lee cada lista y busca los vectores que se especificquen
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

// Crea la lista de historial e incluye una verificacion de objetos vacios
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

// Destructor de todos los archivos llendo uno por uno y separados por cada tipo de objeto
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
