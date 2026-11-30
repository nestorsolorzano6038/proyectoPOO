#pragma once
#include "Inventario.hpp"
#include <string>

// Interfaz de consola del sistema de prestamos.
// Solo se encarga de PEDIR datos al usuario y MOSTRAR resultados;
// toda la logica (reglas, permisos, estados) vive en las clases del modelo.
class Menu
{
private:
    Inventario &inventario; // El menu USA el inventario, no es su duenio

    // Lectura segura de datos (repite la pregunta si la entrada no es valida)
    std::string leerTexto(const std::string &pregunta) const;
    int leerEntero(const std::string &pregunta, int minimo, int maximo) const;
    double leerDecimal(const std::string &pregunta) const;
    bool leerSiNo(const std::string &pregunta) const;
    void pausa() const;

    // Utilidades
    std::string fechaActual() const;
    Persona *pedirPersona(const std::string &pregunta) const;
    Equipo *pedirEquipo(const std::string &pregunta) const;
    void mostrarResultado(bool exito, const Movimiento *movimiento) const;

    // Opciones del menu
    void registrarEquipo();
    void registrarPersona();
    void listarEquipos() const;
    void verDetallesEquipo() const;
    void listarPersonas() const;
    void prestarEquipo();
    void devolverEquipo();
    void enviarMantenimiento();
    void reingresarEquipo();
    void darDeBaja();
    void verHistorial() const;
    void cargarDatosEjemplo();

public:
    Menu(Inventario &inventario);
    void ejecutar();
};
