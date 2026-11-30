#include "Inventario.hpp"
#include "Menu.hpp"
#include "InterfazGrafica.hpp"
#include "VentanaGrafica.hpp"
#include <string>

int main(int argc, char *argv[])
{
    Inventario inventario;

    // Si se ejecuta como "inventario.exe --consola" se usa el menu de texto
    if (argc > 1 && std::string(argv[1]) == "--consola")
    {
        Menu menu(inventario);
        menu.ejecutar();
        return 0;
    }

    // Si no, se abre la interfaz grafica
    InterfazGrafica interfaz(inventario);
    return ejecutarVentanaGrafica(interfaz);
}
