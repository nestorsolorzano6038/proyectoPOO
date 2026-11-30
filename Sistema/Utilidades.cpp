#include "Utilidades.hpp"

#include "Computadora.hpp"
#include "Tablet.hpp"
#include "Accesorio.hpp"
#include "Administrador.hpp"
#include "Estudiante.hpp"
#include "Proveedor.hpp"
#include "Entrada.hpp"

#include <ctime>

std::string fechaActual()
{
    std::time_t ahora = std::time(nullptr);
    char texto[11];
    std::strftime(texto, sizeof(texto), "%Y-%m-%d", std::localtime(&ahora));
    return texto;
}

void cargarDatosEjemplo(Inventario &inventario)
{
    inventario.agregarPersona(new Administrador(inventario.nuevoIdPersona(), "Nestor Solorzano", "nestor.solorzano@coordinacion.udg.mx", "Coordinador"));
    Persona *proveedor = new Proveedor(inventario.nuevoIdPersona(), "Axel Epstein", "ventas@techchidamx.com", "TechChidaMX", "+52 33 1234 5678");
    inventario.agregarPersona(proveedor);
    inventario.agregarPersona(new Estudiante(inventario.nuevoIdPersona(), "Jairo Juarez", "jairo.juarez@alumnos.udg.mx", "221234567", "Ing. Informatica"));
    inventario.agregarPersona(new Estudiante(inventario.nuevoIdPersona(), "Jocsan Camacho", "jocsan.camacho@alumnos.udg.mx", "221765432", "Ing. Informatica"));

    Equipo *equipos[] = {
        new Computadora(inventario.nuevoIdEquipo(), "Laptop 01", "Lenovo", "Legion 5 Pro", 29999.00, "Intel i7 Ultra", 32, 1024),
        new Computadora(inventario.nuevoIdEquipo(), "Laptop 02", "Asus", "Vivobook 16", 19999.00, "AMD Ryzen 5", 16, 512),
        new Tablet(inventario.nuevoIdEquipo(), "Tablet 01", "Apple", "iPad 10", 8999.00, 10.9, "iPadOS", true),
        new Tablet(inventario.nuevoIdEquipo(), "Tablet 02", "Samsung", "Galaxy Tab A9", 4299.00, 11.0, "Android", false),
        new Accesorio(inventario.nuevoIdEquipo(), "Mouse 01", "Logitech", "Superlight 2", 1499.00, "Mouse", "USB"),
        new Accesorio(inventario.nuevoIdEquipo(), "Cargador 01", "Ugreen", "PowerPort 165W", 699.00, "Cargador", "USB-C")};

    // Cada equipo llega al inventario por una Entrada registrada por el proveedor
    for (Equipo *e : equipos)
    {
        inventario.agregarEquipo(e);
        inventario.registrarMovimiento(new Entrada(inventario.nuevoIdMovimiento(), fechaActual(), proveedor, e));
    }
}
