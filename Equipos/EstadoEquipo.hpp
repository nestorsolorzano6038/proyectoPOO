#pragma once
#include <string>

// Enumeración para representar el estado del equipo
enum class estadoEquipo {
    Disponible,
    Prestado,
    Baja,
    EnMantenimiento,
};

// Función para convertir el estado del equipo a una cadena legible
inline std::string estadoEquipoToString(estadoEquipo estado) {
    switch (estado) {
        case estadoEquipo::Disponible:
            return "Esta disponible";
        case estadoEquipo::Prestado:
            return "Fue prestado";
        case estadoEquipo::Baja:
            return "Dado de Baja";
        case estadoEquipo::EnMantenimiento:
            return "En Mantenimiento";
        default:
            return "Desconocido";
    }
}