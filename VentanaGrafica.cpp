// =====================================================================
//  Codigo de plataforma: ventana de Windows + DirectX 11 + Dear ImGui.
//  Esta basado en el ejemplo oficial de ImGui (example_win32_directx11).
//  No tiene nada de la logica del proyecto: solo prepara la ventana y
//  le pide a InterfazGrafica que se dibuje en cada cuadro.
// =====================================================================
#include "VentanaGrafica.hpp"

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

#include <d3d11.h>
#include <windows.h>

// Objetos de DirectX (solo se usan dentro de este archivo)
static ID3D11Device *g_dispositivo = nullptr;
static ID3D11DeviceContext *g_contexto = nullptr;
static IDXGISwapChain *g_cadenaIntercambio = nullptr;
static ID3D11RenderTargetView *g_vistaDestino = nullptr;
static bool g_ventanaOculta = false;
static UINT g_nuevoAncho = 0, g_nuevoAlto = 0;

static void crearVistaDestino()
{
    ID3D11Texture2D *bufferTrasero = nullptr;
    g_cadenaIntercambio->GetBuffer(0, IID_PPV_ARGS(&bufferTrasero));
    g_dispositivo->CreateRenderTargetView(bufferTrasero, nullptr, &g_vistaDestino);
    bufferTrasero->Release();
}

static void liberarVistaDestino()
{
    if (g_vistaDestino)
    {
        g_vistaDestino->Release();
        g_vistaDestino = nullptr;
    }
}

static bool crearDispositivoD3D(HWND ventana)
{
    DXGI_SWAP_CHAIN_DESC descripcion;
    ZeroMemory(&descripcion, sizeof(descripcion));
    descripcion.BufferCount = 2;
    descripcion.BufferDesc.Width = 0;
    descripcion.BufferDesc.Height = 0;
    descripcion.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    descripcion.BufferDesc.RefreshRate.Numerator = 60;
    descripcion.BufferDesc.RefreshRate.Denominator = 1;
    descripcion.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    descripcion.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    descripcion.OutputWindow = ventana;
    descripcion.SampleDesc.Count = 1;
    descripcion.SampleDesc.Quality = 0;
    descripcion.Windowed = TRUE;
    descripcion.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    D3D_FEATURE_LEVEL nivelObtenido;
    const D3D_FEATURE_LEVEL niveles[2] = {D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0};

    HRESULT resultado = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, niveles, 2, D3D11_SDK_VERSION,
        &descripcion, &g_cadenaIntercambio, &g_dispositivo, &nivelObtenido, &g_contexto);

    // Si la tarjeta de video no lo soporta, se usa el modo por software (WARP)
    if (resultado == DXGI_ERROR_UNSUPPORTED)
    {
        resultado = D3D11CreateDeviceAndSwapChain(
            nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, niveles, 2, D3D11_SDK_VERSION,
            &descripcion, &g_cadenaIntercambio, &g_dispositivo, &nivelObtenido, &g_contexto);
    }
    if (resultado != S_OK)
    {
        return false;
    }

    crearVistaDestino();
    return true;
}

static void liberarDispositivoD3D()
{
    liberarVistaDestino();
    if (g_cadenaIntercambio)
    {
        g_cadenaIntercambio->Release();
        g_cadenaIntercambio = nullptr;
    }
    if (g_contexto)
    {
        g_contexto->Release();
        g_contexto = nullptr;
    }
    if (g_dispositivo)
    {
        g_dispositivo->Release();
        g_dispositivo = nullptr;
    }
}

// Funcion de ImGui que procesa el teclado y el mouse
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Recibe los eventos de Windows (cambiar tamano, cerrar, etc.)
static LRESULT WINAPI procesarEventos(HWND ventana, UINT mensaje, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(ventana, mensaje, wParam, lParam))
        return true;

    switch (mensaje)
    {
    case WM_SIZE:
        if (wParam == SIZE_MINIMIZED)
            return 0;
        g_nuevoAncho = (UINT)LOWORD(lParam);
        g_nuevoAlto = (UINT)HIWORD(lParam);
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU) // desactiva el menu de la tecla ALT
            return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProcW(ventana, mensaje, wParam, lParam);
}

int ejecutarVentanaGrafica(InterfazGrafica &interfaz)
{
    // 1. Crear la ventana de Windows
    WNDCLASSEXW clase = {sizeof(clase), CS_CLASSDC, procesarEventos, 0L, 0L,
                         GetModuleHandleW(nullptr), nullptr, nullptr, nullptr, nullptr,
                         L"SistemaPrestamos", nullptr};
    ::RegisterClassExW(&clase);
    HWND ventana = ::CreateWindowW(clase.lpszClassName, L"Sistema de Préstamo de Equipos",
                                   WS_OVERLAPPEDWINDOW, 100, 100, 1280, 800,
                                   nullptr, nullptr, clase.hInstance, nullptr);

    // 2. Iniciar DirectX 11
    if (!crearDispositivoD3D(ventana))
    {
        liberarDispositivoD3D();
        ::UnregisterClassW(clase.lpszClassName, clase.hInstance);
        return 1;
    }
    ::ShowWindow(ventana, SW_SHOWDEFAULT);
    ::UpdateWindow(ventana);

    // 3. Iniciar Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.IniFilename = nullptr; // no crear el archivo imgui.ini
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();
    ImGuiStyle &estilo = ImGui::GetStyle();
    estilo.FrameRounding = 4.0f;
    estilo.TabRounding = 4.0f;
    estilo.WindowPadding = ImVec2(14.0f, 12.0f);

    // Fuente de Windows (Segoe UI) para que se vean bien los acentos.
    // Si no existe, ImGui usa su fuente por defecto.
    const char *rutaFuente = "C:\\Windows\\Fonts\\segoeui.ttf";
    if (GetFileAttributesA(rutaFuente) != INVALID_FILE_ATTRIBUTES)
    {
        io.Fonts->AddFontFromFileTTF(rutaFuente, 19.0f);
    }

    ImGui_ImplWin32_Init(ventana);
    ImGui_ImplDX11_Init(g_dispositivo, g_contexto);

    // 4. Ciclo principal: procesar eventos y dibujar, hasta cerrar la ventana
    const float colorFondo[4] = {0.10f, 0.10f, 0.12f, 1.00f};
    bool terminar = false;
    while (!terminar)
    {
        MSG msg;
        while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
        {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                terminar = true;
        }
        if (terminar)
            break;

        // Si la ventana esta minimizada u oculta, esperar sin dibujar
        if (g_ventanaOculta && g_cadenaIntercambio->Present(0, DXGI_PRESENT_TEST) == DXGI_STATUS_OCCLUDED)
        {
            ::Sleep(10);
            continue;
        }
        g_ventanaOculta = false;

        // Si cambio el tamano de la ventana, ajustar DirectX
        if (g_nuevoAncho != 0 && g_nuevoAlto != 0)
        {
            liberarVistaDestino();
            g_cadenaIntercambio->ResizeBuffers(0, g_nuevoAncho, g_nuevoAlto, DXGI_FORMAT_UNKNOWN, 0);
            g_nuevoAncho = g_nuevoAlto = 0;
            crearVistaDestino();
        }

        // Nuevo cuadro: aqui se dibuja TODA nuestra interfaz
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        interfaz.dibujar();

        ImGui::Render();
        g_contexto->OMSetRenderTargets(1, &g_vistaDestino, nullptr);
        g_contexto->ClearRenderTargetView(g_vistaDestino, colorFondo);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        HRESULT presentado = g_cadenaIntercambio->Present(1, 0); // 1 = sincronizado con el monitor
        g_ventanaOculta = (presentado == DXGI_STATUS_OCCLUDED);
    }

    // 5. Limpiar todo antes de salir
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    liberarDispositivoD3D();
    ::DestroyWindow(ventana);
    ::UnregisterClassW(clase.lpszClassName, clase.hInstance);
    return 0;
}
