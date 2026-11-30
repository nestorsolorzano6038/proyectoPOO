#pragma once
#include "Inventario.hpp"
#include <string>

// Interfaz grafica del sistema hecha con Dear ImGui.
// Igual que el menu de consola: solo PIDE datos y MUESTRA resultados.
// Toda la logica sigue en las clases del modelo (Equipo, Persona, Movimiento, Inventario).
class InterfazGrafica
{
private:
    Inventario &inventario; // La interfaz USA el inventario, no es su duenia

    // Mensaje de resultado que se muestra arriba (verde si salio bien, rojo si no)
    std::string mensaje;
    bool mensajeExito;

    // Seleccion actual en las tablas (-1 = nada seleccionado)
    int equipoSeleccionado;
    int personaSeleccionada;
    int movimientoSeleccionado;

    // ---- Formulario: registrar equipo ----
    int nuevoEquipoTipo; // 0 Computadora, 1 Tablet, 2 Accesorio
    int nuevoEquipoResponsable;
    char eqNombre[64];
    char eqMarca[64];
    char eqModelo[64];
    double eqPrecio;
    char eqProcesador[64];
    int eqRam;
    int eqAlmacenamiento;
    double eqPulgadas;
    char eqSistema[64];
    bool eqLapiz;
    char eqTipoAccesorio[64];
    char eqCompatible[64];

    // ---- Formulario: registrar persona ----
    int nuevaPersonaRol; // 0 Administrador, 1 Estudiante, 2 Proveedor
    char peNombre[64];
    char peCorreo[96];
    char pePuesto[64];
    char peMatricula[32];
    char peCarrera[64];
    char peEmpresa[64];
    char peTelefono[32];

    // ---- Formulario: movimientos ----
    int movTipo; // 0 Prestamo, 1 Devolucion, 2 Mantenimiento, 3 Reingreso, 4 Baja
    int movPersona;
    int movEquipo;
    char movTexto[128]; // descripcion (mantenimiento) o motivo (baja)
    bool movConfirmarBaja;

    // Secciones de la ventana
    void dibujarEncabezado();
    void dibujarPestanaEquipos();
    void dibujarPestanaPersonas();
    void dibujarPestanaMovimientos();
    void dibujarPestanaHistorial();

    // Formularios
    void formularioEquipo();
    void formularioPersona();

    // Ayudas
    bool comboPersona(const char *etiqueta, int &idSeleccionado, bool soloQuienRegistraEntradas);
    bool comboEquipo(const char *etiqueta, int &idSeleccionado);
    void ponerMensaje(const std::string &texto, bool exito);
    void limpiarFormularioEquipo();
    void limpiarFormularioPersona();

public:
    InterfazGrafica(Inventario &inventario);

    // Dibuja la interfaz completa. Se llama una vez por cada cuadro (frame).
    void dibujar();
};
