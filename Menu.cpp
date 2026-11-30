#include "Menu.hpp"

// El menu es el unico lugar (junto con main) que conoce a TODAS las hijas,
// porque aqui es donde se crean los objetos con new.
#include "Computadora.hpp"
#include "Tablet.hpp"
#include "Accesorio.hpp"
#include "Administrador.hpp"
#include "Estudiante.hpp"
#include "Proveedor.hpp"
#include "Entrada.hpp"
#include "Prestamo.hpp"
#include "Devolucion.hpp"
#include "Mantenimiento.hpp"
#include "Baja.hpp"

#include <iostream>
#include <iomanip>
#include <ctime>

// =====================================================================
//  Constructor
// =====================================================================
Menu::Menu(Inventario &inventario) : inventario(inventario) {}

// =====================================================================
//  Lectura segura de datos
// =====================================================================

// Lee una linea completa (permite espacios, por ejemplo "Laptop Lenovo")
std::string Menu::leerTexto(const std::string &pregunta) const
{
    std::string texto;
    while (true)
    {
        std::cout << pregunta;
        std::getline(std::cin, texto);
        if (!texto.empty())
        {
            return texto;
        }
        std::cout << "  No puede quedar vacio.\n";
    }
}

// Lee un entero dentro de un rango. Si el usuario escribe letras, vuelve a preguntar.
int Menu::leerEntero(const std::string &pregunta, int minimo, int maximo) const
{
    while (true)
    {
        std::string texto = leerTexto(pregunta);
        try
        {
            size_t usados = 0;
            int valor = std::stoi(texto, &usados);
            if (usados == texto.size() && valor >= minimo && valor <= maximo)
            {
                return valor;
            }
        }
        catch (...)
        {
            // stoi lanza una excepcion si el texto no es un numero
        }
        std::cout << "  Escribe un numero entre " << minimo << " y " << maximo << ".\n";
    }
}

double Menu::leerDecimal(const std::string &pregunta) const
{
    while (true)
    {
        std::string texto = leerTexto(pregunta);
        try
        {
            size_t usados = 0;
            double valor = std::stod(texto, &usados);
            if (usados == texto.size() && valor >= 0)
            {
                return valor;
            }
        }
        catch (...)
        {
        }
        std::cout << "  Escribe un numero valido (ejemplo: 1499.50).\n";
    }
}

bool Menu::leerSiNo(const std::string &pregunta) const
{
    while (true)
    {
        std::string texto = leerTexto(pregunta + " (s/n): ");
        if (texto == "s" || texto == "S")
            return true;
        if (texto == "n" || texto == "N")
            return false;
        std::cout << "  Responde s o n.\n";
    }
}

void Menu::pausa() const
{
    std::cout << "\nPresiona Enter para continuar...";
    std::string basura;
    std::getline(std::cin, basura);
}

// =====================================================================
//  Utilidades
// =====================================================================

// Regresa la fecha de hoy como texto "AAAA-MM-DD"
std::string Menu::fechaActual() const
{
    std::time_t ahora = std::time(nullptr);
    char texto[11];
    std::strftime(texto, sizeof(texto), "%Y-%m-%d", std::localtime(&ahora));
    return texto;
}

// Pide un id y busca a la persona. Regresa nullptr si no existe.
Persona *Menu::pedirPersona(const std::string &pregunta) const
{
    int id = leerEntero(pregunta, 1, 1000000);
    Persona *persona = inventario.buscarPersona(id);
    if (persona == nullptr)
    {
        std::cout << "  No existe ninguna persona con el id " << id << ".\n";
    }
    return persona;
}

Equipo *Menu::pedirEquipo(const std::string &pregunta) const
{
    int id = leerEntero(pregunta, 1, 1000000);
    Equipo *equipo = inventario.buscarEquipo(id);
    if (equipo == nullptr)
    {
        std::cout << "  No existe ningun equipo con el id " << id << ".\n";
    }
    return equipo;
}

// Muestra si un movimiento salio bien o mal, con el mensaje que dejo ejecutar()
void Menu::mostrarResultado(bool exito, const Movimiento *movimiento) const
{
    std::cout << "\n"
              << (exito ? "[OK] " : "[ERROR] ") << movimiento->getMensaje() << "\n";
}

// =====================================================================
//  Bucle principal
// =====================================================================
void Menu::ejecutar()
{
    int opcion = -1;
    while (opcion != 0)
    {
        std::cout << "\n============================================\n"
                  << "   SISTEMA DE PRESTAMO DE EQUIPOS\n"
                  << "============================================\n"
                  << "  INVENTARIO\n"
                  << "   1. Registrar equipo nuevo\n"
                  << "   2. Registrar persona\n"
                  << "   3. Ver lista de equipos\n"
                  << "   4. Ver detalles de un equipo\n"
                  << "   5. Ver lista de personas\n"
                  << "  MOVIMIENTOS\n"
                  << "   6. Prestar equipo\n"
                  << "   7. Devolver equipo\n"
                  << "   8. Enviar equipo a mantenimiento\n"
                  << "   9. Reingresar equipo de mantenimiento\n"
                  << "  10. Dar de baja un equipo\n"
                  << "  11. Ver historial de movimientos\n"
                  << "  OTROS\n"
                  << "  12. Cargar datos de ejemplo\n"
                  << "   0. Salir\n"
                  << "--------------------------------------------\n";

        opcion = leerEntero("Opcion: ", 0, 12);
        std::cout << "\n";

        switch (opcion)
        {
        case 1: registrarEquipo(); break;
        case 2: registrarPersona(); break;
        case 3: listarEquipos(); break;
        case 4: verDetallesEquipo(); break;
        case 5: listarPersonas(); break;
        case 6: prestarEquipo(); break;
        case 7: devolverEquipo(); break;
        case 8: enviarMantenimiento(); break;
        case 9: reingresarEquipo(); break;
        case 10: darDeBaja(); break;
        case 11: verHistorial(); break;
        case 12: cargarDatosEjemplo(); break;
        case 0: std::cout << "Hasta luego.\n"; break;
        }

        if (opcion != 0)
        {
            pausa();
        }
    }
}

// =====================================================================
//  1. Registrar equipo (queda guardado tambien como una Entrada en el historial)
// =====================================================================
void Menu::registrarEquipo()
{
    std::cout << "--- REGISTRAR EQUIPO NUEVO ---\n";

    // Primero verificamos QUIEN registra, antes de crear nada
    Persona *responsable = pedirPersona("Id de quien registra (administrador o proveedor): ");
    if (responsable == nullptr)
        return;
    if (!responsable->puedeRegistrarEntrada())
    {
        std::cout << "  " << responsable->getNombre() << " (" << responsable->getRol()
                  << ") no tiene permiso para registrar equipos.\n";
        return;
    }

    std::cout << "Tipo de equipo:\n  1. Computadora\n  2. Tablet\n  3. Accesorio\n";
    int tipo = leerEntero("Tipo: ", 1, 3);

    // Datos comunes a cualquier equipo
    std::string nombre = leerTexto("Nombre: ");
    std::string marca = leerTexto("Marca: ");
    std::string modelo = leerTexto("Modelo: ");
    double precio = leerDecimal("Precio: ");

    // Datos propios de cada hija
    Equipo *nuevo = nullptr;
    if (tipo == 1)
    {
        std::string procesador = leerTexto("Procesador: ");
        int ram = leerEntero("RAM (GB): ", 1, 1024);
        int almacenamiento = leerEntero("Almacenamiento (GB): ", 1, 100000);
        nuevo = new Computadora(inventario.nuevoIdEquipo(), nombre, marca, modelo, precio, procesador, ram, almacenamiento);
    }
    else if (tipo == 2)
    {
        double pulgadas = leerDecimal("Pulgadas de pantalla: ");
        std::string sistema = leerTexto("Sistema operativo: ");
        bool lapiz = leerSiNo("Incluye lapiz?");
        nuevo = new Tablet(inventario.nuevoIdEquipo(), nombre, marca, modelo, precio, pulgadas, sistema, lapiz);
    }
    else
    {
        std::string tipoAccesorio = leerTexto("Tipo de accesorio (mouse, cargador...): ");
        std::string compatible = leerTexto("Compatible con: ");
        nuevo = new Accesorio(inventario.nuevoIdEquipo(), nombre, marca, modelo, precio, tipoAccesorio, compatible);
    }

    inventario.agregarEquipo(nuevo);

    // La llegada del equipo queda registrada como Entrada en el historial
    Movimiento *entrada = new Entrada(inventario.nuevoIdMovimiento(), fechaActual(), responsable, nuevo);
    bool exito = inventario.registrarMovimiento(entrada);
    mostrarResultado(exito, entrada);
    std::cout << "Equipo registrado con id " << nuevo->getId() << ".\n";
}

// =====================================================================
//  2. Registrar persona
// =====================================================================
void Menu::registrarPersona()
{
    std::cout << "--- REGISTRAR PERSONA ---\n"
              << "Rol:\n  1. Administrador\n  2. Estudiante\n  3. Proveedor\n";
    int rol = leerEntero("Rol: ", 1, 3);

    std::string nombre = leerTexto("Nombre: ");
    std::string correo = leerTexto("Correo: ");

    Persona *nueva = nullptr;
    if (rol == 1)
    {
        std::string puesto = leerTexto("Puesto: ");
        nueva = new Administrador(inventario.nuevoIdPersona(), nombre, correo, puesto);
    }
    else if (rol == 2)
    {
        std::string matricula = leerTexto("Codigo de matricula: ");
        std::string carrera = leerTexto("Carrera: ");
        nueva = new Estudiante(inventario.nuevoIdPersona(), nombre, correo, matricula, carrera);
    }
    else
    {
        std::string empresa = leerTexto("Empresa: ");
        std::string telefono = leerTexto("Telefono: ");
        nueva = new Proveedor(inventario.nuevoIdPersona(), nombre, correo, empresa, telefono);
    }

    inventario.agregarPersona(nueva);
    std::cout << "\n[OK] " << nueva->getRol() << " registrado con id " << nueva->getId() << ".\n";
}

// =====================================================================
//  3. Lista de equipos (tabla)
// =====================================================================
void Menu::listarEquipos() const
{
    const std::vector<Equipo *> &equipos = inventario.getEquipos();
    std::cout << "--- EQUIPOS (" << equipos.size() << ") ---\n";
    if (equipos.empty())
    {
        std::cout << "No hay equipos registrados.\n";
        return;
    }

    std::cout << std::left
              << std::setw(5) << "ID"
              << std::setw(14) << "Tipo"
              << std::setw(22) << "Nombre"
              << std::setw(14) << "Marca"
              << std::setw(20) << "Estado"
              << "Prestado a\n"
              << std::string(85, '-') << "\n";

    for (const Equipo *e : equipos)
    {
        // Polimorfismo: getTipo() responde distinto segun la clase real del objeto
        std::string prestadoA = "-";
        if (e->getIdPersonaPrestamo() != -1)
        {
            Persona *p = inventario.buscarPersona(e->getIdPersonaPrestamo());
            prestadoA = (p != nullptr) ? p->getNombre() : "?";
        }

        std::cout << std::left
                  << std::setw(5) << e->getId()
                  << std::setw(14) << e->getTipo()
                  << std::setw(22) << e->getNombre()
                  << std::setw(14) << e->getMarca()
                  << std::setw(20) << estadoEquipoToString(e->getEstado())
                  << prestadoA << "\n";
    }
}

// =====================================================================
//  4. Detalles de un equipo
// =====================================================================
void Menu::verDetallesEquipo() const
{
    std::cout << "--- DETALLES DE EQUIPO ---\n";
    Equipo *equipo = pedirEquipo("Id del equipo: ");
    if (equipo == nullptr)
        return;

    // Polimorfismo: cada hija arma sus propios detalles
    std::cout << equipo->getDetalles() << "\n"
              << "Dias maximos de prestamo: " << equipo->getDiasPrestamo() << "\n";
}

// =====================================================================
//  5. Lista de personas (tabla)
// =====================================================================
void Menu::listarPersonas() const
{
    const std::vector<Persona *> &personas = inventario.getPersonas();
    std::cout << "--- PERSONAS (" << personas.size() << ") ---\n";
    if (personas.empty())
    {
        std::cout << "No hay personas registradas.\n";
        return;
    }

    std::cout << std::left
              << std::setw(5) << "ID"
              << std::setw(16) << "Rol"
              << std::setw(24) << "Nombre"
              << std::setw(28) << "Correo"
              << "Puede pedir prestamo\n"
              << std::string(93, '-') << "\n";

    for (const Persona *p : personas)
    {
        // Polimorfismo: getRol() y puedePedirPrestamo() dependen del tipo real
        std::cout << std::left
                  << std::setw(5) << p->getId()
                  << std::setw(16) << p->getRol()
                  << std::setw(24) << p->getNombre()
                  << std::setw(28) << p->getCorreo()
                  << (p->puedePedirPrestamo() ? "Si" : "No") << "\n";
    }
}

// =====================================================================
//  6 a 10. Movimientos
//  Todos siguen el mismo patron: buscar persona y equipo, crear el
//  movimiento, registrarlo en el inventario y mostrar el resultado.
// =====================================================================
void Menu::prestarEquipo()
{
    std::cout << "--- PRESTAR EQUIPO ---\n";
    Persona *persona = pedirPersona("Id del estudiante: ");
    if (persona == nullptr)
        return;
    Equipo *equipo = pedirEquipo("Id del equipo: ");
    if (equipo == nullptr)
        return;

    Movimiento *prestamo = new Prestamo(inventario.nuevoIdMovimiento(), fechaActual(), persona, equipo);
    bool exito = inventario.registrarMovimiento(prestamo);
    mostrarResultado(exito, prestamo);
    if (exito)
    {
        std::cout << "Debe devolverse en un maximo de " << equipo->getDiasPrestamo() << " dias.\n";
    }
}

void Menu::devolverEquipo()
{
    std::cout << "--- DEVOLVER EQUIPO ---\n";
    Persona *persona = pedirPersona("Id de quien devuelve: ");
    if (persona == nullptr)
        return;
    Equipo *equipo = pedirEquipo("Id del equipo: ");
    if (equipo == nullptr)
        return;

    Movimiento *devolucion = new Devolucion(inventario.nuevoIdMovimiento(), fechaActual(), persona, equipo);
    bool exito = inventario.registrarMovimiento(devolucion);
    mostrarResultado(exito, devolucion);
}

void Menu::enviarMantenimiento()
{
    std::cout << "--- ENVIAR A MANTENIMIENTO ---\n";
    Persona *persona = pedirPersona("Id del administrador: ");
    if (persona == nullptr)
        return;
    Equipo *equipo = pedirEquipo("Id del equipo: ");
    if (equipo == nullptr)
        return;
    std::string descripcion = leerTexto("Descripcion del problema: ");

    Movimiento *mantenimiento = new Mantenimiento(inventario.nuevoIdMovimiento(), fechaActual(), persona, equipo, descripcion);
    bool exito = inventario.registrarMovimiento(mantenimiento);
    mostrarResultado(exito, mantenimiento);
}

void Menu::reingresarEquipo()
{
    std::cout << "--- REINGRESAR EQUIPO DE MANTENIMIENTO ---\n";
    Persona *persona = pedirPersona("Id de quien recibe (administrador o proveedor): ");
    if (persona == nullptr)
        return;
    Equipo *equipo = pedirEquipo("Id del equipo: ");
    if (equipo == nullptr)
        return;

    Movimiento *entrada = new Entrada(inventario.nuevoIdMovimiento(), fechaActual(), persona, equipo);
    bool exito = inventario.registrarMovimiento(entrada);
    mostrarResultado(exito, entrada);
}

void Menu::darDeBaja()
{
    std::cout << "--- DAR DE BAJA ---\n";
    Persona *persona = pedirPersona("Id del administrador: ");
    if (persona == nullptr)
        return;
    Equipo *equipo = pedirEquipo("Id del equipo: ");
    if (equipo == nullptr)
        return;
    std::string motivo = leerTexto("Motivo de la baja: ");

    if (!leerSiNo("La baja es definitiva. Confirmas?"))
    {
        std::cout << "Operacion cancelada.\n";
        return;
    }

    Movimiento *baja = new Baja(inventario.nuevoIdMovimiento(), fechaActual(), persona, equipo, motivo);
    bool exito = inventario.registrarMovimiento(baja);
    mostrarResultado(exito, baja);
}

// =====================================================================
//  11. Historial
// =====================================================================
void Menu::verHistorial() const
{
    const std::vector<Movimiento *> &historial = inventario.getHistorial();
    std::cout << "--- HISTORIAL (" << historial.size() << " movimientos) ---\n";
    if (historial.empty())
    {
        std::cout << "Todavia no hay movimientos.\n";
        return;
    }

    for (const Movimiento *m : historial)
    {
        // Polimorfismo: getDetalles() de Movimiento llama a getTipo() de cada hija,
        // y Mantenimiento/Baja agregan su propia linea extra.
        std::cout << "\n#" << m->getId() << "\n"
                  << m->getDetalles() << "\n";
    }
}

// =====================================================================
//  12. Datos de ejemplo (para probar o presentar rapido)
// =====================================================================
void Menu::cargarDatosEjemplo()
{
    if (!inventario.getEquipos().empty() || !inventario.getPersonas().empty())
    {
        if (!leerSiNo("Ya hay datos registrados. Agregar los de ejemplo de todas formas?"))
            return;
    }

    Persona *admin = new Administrador(inventario.nuevoIdPersona(), "Laura Gomez", "laura.gomez@udg.mx", "Coordinadora");
    Persona *proveedor = new Proveedor(inventario.nuevoIdPersona(), "Carlos Ruiz", "ventas@techmx.com", "TechMX", "+52 33 1234 5678");
    inventario.agregarPersona(admin);
    inventario.agregarPersona(proveedor);
    Persona *ana = new Estudiante(inventario.nuevoIdPersona(), "Ana Lopez", "ana.lopez@alumnos.udg.mx", "221234567", "Ing. Computacion");
    Persona *diego = new Estudiante(inventario.nuevoIdPersona(), "Diego Torres", "diego.torres@alumnos.udg.mx", "221765432", "Ing. Informatica");
    inventario.agregarPersona(ana);
    inventario.agregarPersona(diego);

    Equipo *equipos[] = {
        new Computadora(inventario.nuevoIdEquipo(), "Laptop 01", "Lenovo", "ThinkPad E14", 18999.00, "Intel i5", 16, 512),
        new Computadora(inventario.nuevoIdEquipo(), "Laptop 02", "Dell", "Inspiron 15", 15499.00, "AMD Ryzen 5", 8, 256),
        new Tablet(inventario.nuevoIdEquipo(), "Tablet 01", "Apple", "iPad 10", 8999.00, 10.9, "iPadOS", true),
        new Tablet(inventario.nuevoIdEquipo(), "Tablet 02", "Samsung", "Galaxy Tab A9", 4299.00, 11.0, "Android", false),
        new Accesorio(inventario.nuevoIdEquipo(), "Mouse 01", "Logitech", "M170", 249.00, "Mouse", "USB"),
        new Accesorio(inventario.nuevoIdEquipo(), "Cargador 01", "Anker", "PowerPort 65W", 699.00, "Cargador", "USB-C")};

    // Cada equipo llega por una Entrada registrada por el proveedor
    for (Equipo *e : equipos)
    {
        inventario.agregarEquipo(e);
        inventario.registrarMovimiento(new Entrada(inventario.nuevoIdMovimiento(), fechaActual(), proveedor, e));
    }

    std::cout << "[OK] Datos de ejemplo cargados: 4 personas y 6 equipos.\n"
              << "     Administrador: id " << admin->getId()
              << " | Proveedor: id " << proveedor->getId()
              << " | Estudiantes: ids " << ana->getId() << " y " << diego->getId() << "\n";
}
