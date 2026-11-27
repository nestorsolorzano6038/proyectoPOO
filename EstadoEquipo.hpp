#pragma once
#include <string>

enum class estadoEquipo {
    Disponible,
    Prestado,
    Baja,
    EnMantenimiento,
};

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