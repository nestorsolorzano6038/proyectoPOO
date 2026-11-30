#pragma once
#include "Inventario.hpp"
#include <string>

// Funciones de apoyo que comparten el menu de consola y la interfaz grafica.

// Regresa la fecha de hoy como texto "AAAA-MM-DD"
std::string fechaActual();

// Llena el inventario con personas y equipos de ejemplo (para probar o presentar)
void cargarDatosEjemplo(Inventario &inventario);
