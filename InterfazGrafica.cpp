#include "InterfazGrafica.hpp"
#include "Utilidades.hpp"

// Igual que en el menu: aqui se crean los objetos, asi que se incluyen todas las hijas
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

#include "imgui.h"
#include <cstring>
#include <string>

// =====================================================================
//  Colores (constantes de apoyo, solo para la presentacion)
// =====================================================================
static const ImVec4 COLOR_VERDE(0.45f, 0.85f, 0.45f, 1.0f);
static const ImVec4 COLOR_ROJO(0.95f, 0.45f, 0.45f, 1.0f);
static const ImVec4 COLOR_AMARILLO(0.95f, 0.80f, 0.35f, 1.0f);
static const ImVec4 COLOR_AZUL(0.45f, 0.70f, 1.0f, 1.0f);
static const ImVec4 COLOR_GRIS(0.55f, 0.55f, 0.55f, 1.0f);

// Elige un color segun el estado del equipo
static ImVec4 colorEstado(estadoEquipo estado)
{
    switch (estado)
    {
    case estadoEquipo::Disponible:
        return COLOR_VERDE;
    case estadoEquipo::Prestado:
        return COLOR_AZUL;
    case estadoEquipo::EnMantenimiento:
        return COLOR_AMARILLO;
    case estadoEquipo::Baja:
        return COLOR_GRIS;
    }
    return COLOR_GRIS;
}

// Deja vacio un arreglo de caracteres de los que usa ImGui para los campos de texto
static void vaciar(char *buffer)
{
    buffer[0] = '\0';
}

// =====================================================================
//  Constructor: deja todos los formularios vacios
// =====================================================================
InterfazGrafica::InterfazGrafica(Inventario &inventario)
    : inventario(inventario), mensaje(""), mensajeExito(true),
      equipoSeleccionado(-1), personaSeleccionada(-1), movimientoSeleccionado(-1),
      nuevoEquipoTipo(0), nuevoEquipoResponsable(-1), eqPrecio(0.0), eqRam(8), eqAlmacenamiento(256),
      eqPulgadas(10.0), eqLapiz(false),
      nuevaPersonaRol(1),
      movTipo(0), movPersona(-1), movEquipo(-1), movConfirmarBaja(false)
{
    limpiarFormularioEquipo();
    limpiarFormularioPersona();
    vaciar(movTexto);
}

void InterfazGrafica::limpiarFormularioEquipo()
{
    vaciar(eqNombre);
    vaciar(eqMarca);
    vaciar(eqModelo);
    vaciar(eqProcesador);
    vaciar(eqSistema);
    vaciar(eqTipoAccesorio);
    vaciar(eqCompatible);
    eqPrecio = 0.0;
    eqRam = 8;
    eqAlmacenamiento = 256;
    eqPulgadas = 10.0;
    eqLapiz = false;
}

void InterfazGrafica::limpiarFormularioPersona()
{
    vaciar(peNombre);
    vaciar(peCorreo);
    vaciar(pePuesto);
    vaciar(peMatricula);
    vaciar(peCarrera);
    vaciar(peEmpresa);
    vaciar(peTelefono);
}

void InterfazGrafica::ponerMensaje(const std::string &texto, bool exito)
{
    mensaje = texto;
    mensajeExito = exito;
}

// =====================================================================
//  Ventana principal: ocupa toda la ventana de Windows y tiene pestanas
// =====================================================================
void InterfazGrafica::dibujar()
{
    const ImGuiViewport *vista = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(vista->WorkPos);
    ImGui::SetNextWindowSize(vista->WorkSize);

    ImGuiWindowFlags banderas = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings |
                                ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("Sistema de prestamo de equipos", nullptr, banderas);

    dibujarEncabezado();

    if (ImGui::BeginTabBar("Pestanas"))
    {
        if (ImGui::BeginTabItem("Equipos"))
        {
            dibujarPestanaEquipos();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Personas"))
        {
            dibujarPestanaPersonas();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Movimientos"))
        {
            dibujarPestanaMovimientos();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Historial"))
        {
            dibujarPestanaHistorial();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    ImGui::End();
}

// =====================================================================
//  Encabezado: titulo, contadores, boton de datos de ejemplo y mensaje
// =====================================================================
void InterfazGrafica::dibujarEncabezado()
{
    ImGui::TextColored(COLOR_AZUL, "SISTEMA DE PRÉSTAMO DE EQUIPOS");
    ImGui::SameLine();
    ImGui::TextDisabled("|  Equipos: %d   Personas: %d   Movimientos: %d",
                        (int)inventario.getEquipos().size(),
                        (int)inventario.getPersonas().size(),
                        (int)inventario.getHistorial().size());

    ImGui::SameLine(ImGui::GetWindowWidth() - 230.0f);
    if (ImGui::Button("Cargar datos de ejemplo"))
    {
        cargarDatosEjemplo(inventario);
        ponerMensaje("Datos de ejemplo cargados: 4 personas y 6 equipos.", true);
    }

    // Mensaje del ultimo resultado
    if (!mensaje.empty())
    {
        ImGui::TextColored(mensajeExito ? COLOR_VERDE : COLOR_ROJO, "%s %s",
                           mensajeExito ? "[OK]" : "[ERROR]", mensaje.c_str());
    }
    else
    {
        ImGui::TextDisabled("Selecciona una pestaña para comenzar.");
    }
    ImGui::Separator();
}

// =====================================================================
//  Ayudas: listas desplegables de personas y equipos
// =====================================================================
bool InterfazGrafica::comboPersona(const char *etiqueta, int &idSeleccionado, bool soloQuienRegistraEntradas)
{
    Persona *actual = inventario.buscarPersona(idSeleccionado);
    std::string vistaPrevia = (actual != nullptr)
                                  ? std::to_string(actual->getId()) + " - " + actual->getNombre() + " (" + actual->getRol() + ")"
                                  : "Selecciona...";

    bool cambio = false;
    if (ImGui::BeginCombo(etiqueta, vistaPrevia.c_str()))
    {
        for (Persona *p : inventario.getPersonas())
        {
            // Polimorfismo: cada tipo de persona responde si puede registrar entradas
            if (soloQuienRegistraEntradas && !p->puedeRegistrarEntrada())
                continue;

            std::string texto = std::to_string(p->getId()) + " - " + p->getNombre() + " (" + p->getRol() + ")";
            bool seleccionado = (p->getId() == idSeleccionado);
            ImGui::PushID(p->getId());
            if (ImGui::Selectable(texto.c_str(), seleccionado))
            {
                idSeleccionado = p->getId();
                cambio = true;
            }
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    return cambio;
}

bool InterfazGrafica::comboEquipo(const char *etiqueta, int &idSeleccionado)
{
    Equipo *actual = inventario.buscarEquipo(idSeleccionado);
    std::string vistaPrevia = (actual != nullptr)
                                  ? std::to_string(actual->getId()) + " - " + actual->getNombre() + " [" + estadoEquipoToString(actual->getEstado()) + "]"
                                  : "Selecciona...";

    bool cambio = false;
    if (ImGui::BeginCombo(etiqueta, vistaPrevia.c_str()))
    {
        for (Equipo *e : inventario.getEquipos())
        {
            std::string texto = std::to_string(e->getId()) + " - " + e->getNombre() + " (" + e->getTipo() + ") [" + estadoEquipoToString(e->getEstado()) + "]";
            bool seleccionado = (e->getId() == idSeleccionado);
            ImGui::PushID(e->getId());
            ImGui::PushStyleColor(ImGuiCol_Text, colorEstado(e->getEstado()));
            if (ImGui::Selectable(texto.c_str(), seleccionado))
            {
                idSeleccionado = e->getId();
                cambio = true;
            }
            ImGui::PopStyleColor();
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    return cambio;
}

// =====================================================================
//  Pestana EQUIPOS: tabla + detalles del seleccionado + formulario
// =====================================================================
void InterfazGrafica::dibujarPestanaEquipos()
{
    const std::vector<Equipo *> &equipos = inventario.getEquipos();
    float altoTabla = ImGui::GetContentRegionAvail().y * 0.5f;

    ImGuiTableFlags banderas = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                               ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable;

    if (ImGui::BeginTable("TablaEquipos", 8, banderas, ImVec2(0.0f, altoTabla)))
    {
        ImGui::TableSetupScrollFreeze(0, 1); // el encabezado se queda fijo al hacer scroll
        ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 40.0f);
        ImGui::TableSetupColumn("Tipo");
        ImGui::TableSetupColumn("Nombre");
        ImGui::TableSetupColumn("Marca");
        ImGui::TableSetupColumn("Modelo");
        ImGui::TableSetupColumn("Estado");
        ImGui::TableSetupColumn("Prestado a");
        ImGui::TableSetupColumn("Días máx.", ImGuiTableColumnFlags_WidthFixed, 70.0f);
        ImGui::TableHeadersRow();

        for (Equipo *e : equipos)
        {
            ImGui::TableNextRow();
            ImGui::PushID(e->getId());

            // Columna 0: el id es "seleccionable" y abarca toda la fila
            ImGui::TableSetColumnIndex(0);
            std::string id = std::to_string(e->getId());
            if (ImGui::Selectable(id.c_str(), equipoSeleccionado == e->getId(), ImGuiSelectableFlags_SpanAllColumns))
            {
                equipoSeleccionado = e->getId();
            }

            // Polimorfismo: getTipo() y getDiasPrestamo() dependen de la clase real
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(e->getTipo().c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(e->getNombre().c_str());
            ImGui::TableSetColumnIndex(3);
            ImGui::TextUnformatted(e->getMarca().c_str());
            ImGui::TableSetColumnIndex(4);
            ImGui::TextUnformatted(e->getModelo().c_str());
            ImGui::TableSetColumnIndex(5);
            ImGui::TextColored(colorEstado(e->getEstado()), "%s", estadoEquipoToString(e->getEstado()).c_str());

            ImGui::TableSetColumnIndex(6);
            if (e->getIdPersonaPrestamo() != -1)
            {
                Persona *p = inventario.buscarPersona(e->getIdPersonaPrestamo());
                ImGui::TextUnformatted(p != nullptr ? p->getNombre().c_str() : "?");
            }
            else
            {
                ImGui::TextDisabled("-");
            }

            ImGui::TableSetColumnIndex(7);
            ImGui::Text("%d", e->getDiasPrestamo());

            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    if (equipos.empty())
    {
        ImGui::TextDisabled("No hay equipos. Registra uno abajo o usa \"Cargar datos de ejemplo\".");
    }

    ImGui::Spacing();

    // Parte de abajo: dos columnas (detalles | formulario)
    if (ImGui::BeginTable("AbajoEquipos", 2, ImGuiTableFlags_BordersInnerV))
    {
        ImGui::TableNextRow();

        ImGui::TableSetColumnIndex(0);
        ImGui::SeparatorText("Detalles del equipo seleccionado");
        Equipo *seleccionado = inventario.buscarEquipo(equipoSeleccionado);
        if (seleccionado != nullptr)
        {
            // Polimorfismo: cada hija arma sus propios detalles
            ImGui::TextWrapped("%s", seleccionado->getDetalles().c_str());
        }
        else
        {
            ImGui::TextDisabled("Haz clic en una fila de la tabla.");
        }

        ImGui::TableSetColumnIndex(1);
        ImGui::SeparatorText("Registrar equipo nuevo");
        formularioEquipo();

        ImGui::EndTable();
    }
}

void InterfazGrafica::formularioEquipo()
{
    ImGui::PushID("FormEquipo");

    comboPersona("Registra", nuevoEquipoResponsable, true);
    ImGui::Combo("Tipo", &nuevoEquipoTipo, "Computadora\0Tablet\0Accesorio\0");

    ImGui::InputText("Nombre", eqNombre, IM_ARRAYSIZE(eqNombre));
    ImGui::InputText("Marca", eqMarca, IM_ARRAYSIZE(eqMarca));
    ImGui::InputText("Modelo", eqModelo, IM_ARRAYSIZE(eqModelo));
    ImGui::InputDouble("Precio", &eqPrecio, 100.0, 1000.0, "%.2f");

    // Campos propios de cada hija
    if (nuevoEquipoTipo == 0)
    {
        ImGui::InputText("Procesador", eqProcesador, IM_ARRAYSIZE(eqProcesador));
        ImGui::InputInt("RAM (GB)", &eqRam);
        ImGui::InputInt("Almacenamiento (GB)", &eqAlmacenamiento);
    }
    else if (nuevoEquipoTipo == 1)
    {
        ImGui::InputDouble("Pulgadas", &eqPulgadas, 0.1, 1.0, "%.1f");
        ImGui::InputText("Sistema operativo", eqSistema, IM_ARRAYSIZE(eqSistema));
        ImGui::Checkbox("Incluye lápiz", &eqLapiz);
    }
    else
    {
        ImGui::InputText("Tipo de accesorio", eqTipoAccesorio, IM_ARRAYSIZE(eqTipoAccesorio));
        ImGui::InputText("Compatible con", eqCompatible, IM_ARRAYSIZE(eqCompatible));
    }

    if (ImGui::Button("Registrar equipo"))
    {
        Persona *responsable = inventario.buscarPersona(nuevoEquipoResponsable);

        // Validaciones de la interfaz (que los campos no esten vacios)
        if (responsable == nullptr)
        {
            ponerMensaje("Selecciona quién registra el equipo (administrador o proveedor).", false);
        }
        else if (std::strlen(eqNombre) == 0 || std::strlen(eqMarca) == 0 || std::strlen(eqModelo) == 0)
        {
            ponerMensaje("Nombre, marca y modelo son obligatorios.", false);
        }
        else if (eqPrecio < 0 || eqRam <= 0 || eqAlmacenamiento <= 0 || eqPulgadas <= 0)
        {
            ponerMensaje("Los valores numéricos deben ser positivos.", false);
        }
        else
        {
            Equipo *nuevo = nullptr;
            int id = inventario.nuevoIdEquipo();
            if (nuevoEquipoTipo == 0)
                nuevo = new Computadora(id, eqNombre, eqMarca, eqModelo, eqPrecio, eqProcesador, eqRam, eqAlmacenamiento);
            else if (nuevoEquipoTipo == 1)
                nuevo = new Tablet(id, eqNombre, eqMarca, eqModelo, eqPrecio, eqPulgadas, eqSistema, eqLapiz);
            else
                nuevo = new Accesorio(id, eqNombre, eqMarca, eqModelo, eqPrecio, eqTipoAccesorio, eqCompatible);

            inventario.agregarEquipo(nuevo);

            // La llegada del equipo queda en el historial como una Entrada
            Movimiento *entrada = new Entrada(inventario.nuevoIdMovimiento(), fechaActual(), responsable, nuevo);
            bool exito = inventario.registrarMovimiento(entrada);
            ponerMensaje("Equipo registrado con id " + std::to_string(id) + ". " + entrada->getMensaje(), exito);

            equipoSeleccionado = id;
            limpiarFormularioEquipo();
        }
    }

    ImGui::PopID();
}

// =====================================================================
//  Pestana PERSONAS: tabla + detalles + formulario
// =====================================================================
void InterfazGrafica::dibujarPestanaPersonas()
{
    const std::vector<Persona *> &personas = inventario.getPersonas();
    float altoTabla = ImGui::GetContentRegionAvail().y * 0.5f;

    ImGuiTableFlags banderas = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                               ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable;

    if (ImGui::BeginTable("TablaPersonas", 5, banderas, ImVec2(0.0f, altoTabla)))
    {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 40.0f);
        ImGui::TableSetupColumn("Rol");
        ImGui::TableSetupColumn("Nombre");
        ImGui::TableSetupColumn("Correo");
        ImGui::TableSetupColumn("¿Puede pedir préstamo?");
        ImGui::TableHeadersRow();

        for (Persona *p : personas)
        {
            ImGui::TableNextRow();
            ImGui::PushID(p->getId());

            ImGui::TableSetColumnIndex(0);
            std::string id = std::to_string(p->getId());
            if (ImGui::Selectable(id.c_str(), personaSeleccionada == p->getId(), ImGuiSelectableFlags_SpanAllColumns))
            {
                personaSeleccionada = p->getId();
            }

            // Polimorfismo: getRol() y puedePedirPrestamo() dependen de la clase real
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(p->getRol().c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(p->getNombre().c_str());
            ImGui::TableSetColumnIndex(3);
            ImGui::TextUnformatted(p->getCorreo().c_str());
            ImGui::TableSetColumnIndex(4);
            bool puede = p->puedePedirPrestamo();
            ImGui::TextColored(puede ? COLOR_VERDE : COLOR_GRIS, "%s", puede ? "Sí" : "No");

            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    if (personas.empty())
    {
        ImGui::TextDisabled("No hay personas. Registra una abajo o usa \"Cargar datos de ejemplo\".");
    }

    ImGui::Spacing();

    if (ImGui::BeginTable("AbajoPersonas", 2, ImGuiTableFlags_BordersInnerV))
    {
        ImGui::TableNextRow();

        ImGui::TableSetColumnIndex(0);
        ImGui::SeparatorText("Detalles de la persona seleccionada");
        Persona *seleccionada = inventario.buscarPersona(personaSeleccionada);
        if (seleccionada != nullptr)
        {
            ImGui::TextWrapped("%s", seleccionada->getDetalles().c_str());
        }
        else
        {
            ImGui::TextDisabled("Haz clic en una fila de la tabla.");
        }

        ImGui::TableSetColumnIndex(1);
        ImGui::SeparatorText("Registrar persona");
        formularioPersona();

        ImGui::EndTable();
    }
}

void InterfazGrafica::formularioPersona()
{
    ImGui::PushID("FormPersona");

    ImGui::Combo("Rol", &nuevaPersonaRol, "Administrador\0Estudiante\0Proveedor\0");
    ImGui::InputText("Nombre", peNombre, IM_ARRAYSIZE(peNombre));
    ImGui::InputText("Correo", peCorreo, IM_ARRAYSIZE(peCorreo));

    if (nuevaPersonaRol == 0)
    {
        ImGui::InputText("Puesto", pePuesto, IM_ARRAYSIZE(pePuesto));
    }
    else if (nuevaPersonaRol == 1)
    {
        ImGui::InputText("Matrícula", peMatricula, IM_ARRAYSIZE(peMatricula));
        ImGui::InputText("Carrera", peCarrera, IM_ARRAYSIZE(peCarrera));
    }
    else
    {
        ImGui::InputText("Empresa", peEmpresa, IM_ARRAYSIZE(peEmpresa));
        ImGui::InputText("Teléfono", peTelefono, IM_ARRAYSIZE(peTelefono));
    }

    if (ImGui::Button("Registrar persona"))
    {
        if (std::strlen(peNombre) == 0 || std::strlen(peCorreo) == 0)
        {
            ponerMensaje("Nombre y correo son obligatorios.", false);
        }
        else
        {
            Persona *nueva = nullptr;
            int id = inventario.nuevoIdPersona();
            if (nuevaPersonaRol == 0)
                nueva = new Administrador(id, peNombre, peCorreo, pePuesto);
            else if (nuevaPersonaRol == 1)
                nueva = new Estudiante(id, peNombre, peCorreo, peMatricula, peCarrera);
            else
                nueva = new Proveedor(id, peNombre, peCorreo, peEmpresa, peTelefono);

            inventario.agregarPersona(nueva);
            ponerMensaje(nueva->getRol() + " registrado con id " + std::to_string(id) + ".", true);
            personaSeleccionada = id;
            limpiarFormularioPersona();
        }
    }

    ImGui::PopID();
}

// =====================================================================
//  Pestana MOVIMIENTOS: elegir tipo, persona y equipo, y ejecutar
// =====================================================================
void InterfazGrafica::dibujarPestanaMovimientos()
{
    ImGui::SeparatorText("Nuevo movimiento");

    ImGui::RadioButton("Préstamo", &movTipo, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Devolución", &movTipo, 1);
    ImGui::SameLine();
    ImGui::RadioButton("Mantenimiento", &movTipo, 2);
    ImGui::SameLine();
    ImGui::RadioButton("Reingreso de mantenimiento", &movTipo, 3);
    ImGui::SameLine();
    ImGui::RadioButton("Baja", &movTipo, 4);

    ImGui::Spacing();

    // Una pequena guia de quien puede hacer cada movimiento
    const char *ayuda[] = {
        "Un estudiante se lleva un equipo disponible (respeta su límite de préstamos).",
        "El estudiante que tiene el equipo lo regresa.",
        "Un administrador envía un equipo disponible a reparación.",
        "Un administrador o proveedor registra que el equipo regresó de reparación.",
        "Un administrador retira un equipo para siempre (no puede estar prestado)."};
    ImGui::TextDisabled("%s", ayuda[movTipo]);

    ImGui::SetNextItemWidth(450.0f);
    comboPersona("Persona", movPersona, false);
    ImGui::SetNextItemWidth(450.0f);
    comboEquipo("Equipo", movEquipo);

    if (movTipo == 2)
    {
        ImGui::SetNextItemWidth(450.0f);
        ImGui::InputText("Descripción del problema", movTexto, IM_ARRAYSIZE(movTexto));
    }
    else if (movTipo == 4)
    {
        ImGui::SetNextItemWidth(450.0f);
        ImGui::InputText("Motivo de la baja", movTexto, IM_ARRAYSIZE(movTexto));
        ImGui::Checkbox("Confirmo que la baja es definitiva", &movConfirmarBaja);
    }

    ImGui::Spacing();
    if (ImGui::Button("Registrar movimiento", ImVec2(220.0f, 0.0f)))
    {
        Persona *persona = inventario.buscarPersona(movPersona);
        Equipo *equipo = inventario.buscarEquipo(movEquipo);

        if (persona == nullptr || equipo == nullptr)
        {
            ponerMensaje("Selecciona una persona y un equipo.", false);
        }
        else if ((movTipo == 2 || movTipo == 4) && std::strlen(movTexto) == 0)
        {
            ponerMensaje(movTipo == 2 ? "Escribe la descripción del problema." : "Escribe el motivo de la baja.", false);
        }
        else if (movTipo == 4 && !movConfirmarBaja)
        {
            ponerMensaje("Marca la casilla para confirmar la baja definitiva.", false);
        }
        else
        {
            int id = inventario.nuevoIdMovimiento();
            std::string fecha = fechaActual();
            Movimiento *movimiento = nullptr;

            switch (movTipo)
            {
            case 0:
                movimiento = new Prestamo(id, fecha, persona, equipo);
                break;
            case 1:
                movimiento = new Devolucion(id, fecha, persona, equipo);
                break;
            case 2:
                movimiento = new Mantenimiento(id, fecha, persona, equipo, movTexto);
                break;
            case 3:
                movimiento = new Entrada(id, fecha, persona, equipo);
                break;
            default:
                movimiento = new Baja(id, fecha, persona, equipo, movTexto);
                break;
            }

            // Toda la validacion la hace ejecutar() de cada movimiento (polimorfismo)
            bool exito = inventario.registrarMovimiento(movimiento);
            std::string texto = movimiento->getMensaje();
            if (exito && movTipo == 0)
            {
                texto += " Debe devolverse en máximo " + std::to_string(equipo->getDiasPrestamo()) + " días.";
            }
            ponerMensaje(texto, exito);

            if (exito)
            {
                vaciar(movTexto);
                movConfirmarBaja = false;
            }
        }
    }

    // Vista rapida del equipo elegido
    Equipo *equipo = inventario.buscarEquipo(movEquipo);
    if (equipo != nullptr)
    {
        ImGui::Spacing();
        ImGui::SeparatorText("Equipo seleccionado");
        ImGui::TextWrapped("%s", equipo->getDetalles().c_str());
    }
}

// =====================================================================
//  Pestana HISTORIAL: tabla de todos los movimientos + detalles
// =====================================================================
void InterfazGrafica::dibujarPestanaHistorial()
{
    const std::vector<Movimiento *> &historial = inventario.getHistorial();
    float altoTabla = ImGui::GetContentRegionAvail().y * 0.65f;

    ImGuiTableFlags banderas = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                               ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable;

    if (ImGui::BeginTable("TablaHistorial", 6, banderas, ImVec2(0.0f, altoTabla)))
    {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 40.0f);
        ImGui::TableSetupColumn("Tipo");
        ImGui::TableSetupColumn("Fecha");
        ImGui::TableSetupColumn("Responsable");
        ImGui::TableSetupColumn("Equipo");
        ImGui::TableSetupColumn("Mensaje", ImGuiTableColumnFlags_WidthStretch, 3.0f);
        ImGui::TableHeadersRow();

        // Del mas reciente al mas antiguo
        for (int i = (int)historial.size() - 1; i >= 0; i--)
        {
            const Movimiento *m = historial.at(i);
            ImGui::TableNextRow();
            ImGui::PushID(m->getId());

            ImGui::TableSetColumnIndex(0);
            std::string id = std::to_string(m->getId());
            if (ImGui::Selectable(id.c_str(), movimientoSeleccionado == m->getId(), ImGuiSelectableFlags_SpanAllColumns))
            {
                movimientoSeleccionado = m->getId();
            }

            // Polimorfismo: getTipo() responde segun la clase real del movimiento
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(m->getTipo().c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(m->getFecha().c_str());
            ImGui::TableSetColumnIndex(3);
            ImGui::TextUnformatted(m->getResponsable() != nullptr ? m->getResponsable()->getNombre().c_str() : "-");
            ImGui::TableSetColumnIndex(4);
            ImGui::TextUnformatted(m->getEquipo() != nullptr ? m->getEquipo()->getNombre().c_str() : "-");
            ImGui::TableSetColumnIndex(5);
            ImGui::TextUnformatted(m->getMensaje().c_str());

            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    if (historial.empty())
    {
        ImGui::TextDisabled("Todavía no hay movimientos.");
    }

    ImGui::SeparatorText("Detalles del movimiento seleccionado");
    const Movimiento *seleccionado = nullptr;
    for (const Movimiento *m : historial)
    {
        if (m->getId() == movimientoSeleccionado)
        {
            seleccionado = m;
        }
    }
    if (seleccionado != nullptr)
    {
        // Polimorfismo: Mantenimiento y Baja agregan su propia linea a getDetalles()
        ImGui::TextWrapped("%s", seleccionado->getDetalles().c_str());
    }
    else
    {
        ImGui::TextDisabled("Haz clic en una fila de la tabla.");
    }
}
