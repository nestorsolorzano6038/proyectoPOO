#pragma once
#include "InterfazGrafica.hpp"

// Crea la ventana de Windows, inicia DirectX 11 y Dear ImGui, y repite el ciclo
// de dibujo hasta que el usuario cierra la ventana.
// Regresa 0 si todo salio bien, o 1 si no se pudo iniciar DirectX.
int ejecutarVentanaGrafica(InterfazGrafica &interfaz);
