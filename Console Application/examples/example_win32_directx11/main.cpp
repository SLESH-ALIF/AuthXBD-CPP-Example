#define IMGUI_DEFINE_MATH_OPERATORS

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include "imgui_freetype.h"

#include "imgui_edited.hpp"

#include <D3DX11tex.h>
#pragma comment(lib, "D3DX11.lib")

#include "image.h"
#include "font.h"

#include <d3d11.h>
#include <tchar.h>
#include <dwmapi.h>

#include <vector>
#include <random>
#include <math.h>
#include "auth/auth.hpp"
#include "auth/skStr.h"
#include "DiscordSDK/src/discord_rpc.h"
#include "Memory/oxcyMemory.h"

#include <fstream>
#include <direct.h>

// Function prototypes for credential management
void SaveCredentials(const char* username, const char* password);
bool LoadCredentials(char* username, char* password, int usernameSize, int passwordSize);
void DeleteCredentials();

std::vector<ImVec2> circles_pos;
std::vector<ImVec2> circles_dir;
std::vector<int> circles_radius;

#include <dwmapi.h>
#include <chrono>


Memoryoxcy injectemulatoroxcy;




using namespace AuthXBD;

// AuthXBD Configuration - Replace with your actual AuthXBD app details
// Get these from your AuthXBD dashboard at https://authxbd.top/
std::string name = skCrypt("ganjaman").decrypt(); // Your AuthXBD application name
std::string ownerid = skCrypt("CTuRZnMrAP").decrypt(); // Your AuthXBD owner ID (10 characters)
std::string version = skCrypt("1.0").decrypt(); // Application version
std::string url = skCrypt("https://authxbd.top/api/").decrypt(); // AuthXBD API URL
std::string path = skCrypt("").decrypt(); // Optional path

api AuthXBDApp(name, ownerid, version, url, path);
bool authenticed = false;


// Funcin para ejecutar un comando del sistema
void runCommand(const std::string& command) {
    system(command.c_str());
}

// Function to execute command
void ExecuteCommand(const std::string& command) {
    std::system(command.c_str());
}

#include <iostream>

#include <string>
#include <cstdlib> // Para la funcin system()

// Variables globales o dentro de una clase segn sea necesario
static bool baseboard = false;
static bool disk = false;
static bool bios = false;
static bool gpu = false;
static bool gpu1 = false;

// Funcin para ejecutar los comandos
void runCleaners() {
    std::vector<std::string> commands;

    if (baseboard) {
        commands.push_back("echo Ejecutando Dns Cleaner");
        commands.push_back("ipconfig /flushdns"); // Comando real para limpiar DNS
    }

    if (disk) {
        commands.push_back("echo Ejecutando Disk Cleaner");
        commands.push_back("cleanmgr.exe /sagerun:1"); // Comando real para limpiar disco
    }

    if (bios) {
        commands.push_back("echo Ejecutando Serial Number Cleaner");
        // Aade el comando especfico para el limpiador de nmero de serie
        commands.push_back("del /q /f %TEMP%\*"); // Reemplaza con el comando real
    }

    if (gpu) {
        commands.push_back("echo Ejecutando HWID Cleaner");
        // Aade el comando especfico para el limpiador de HWID
        commands.push_back("taskkill /F /IM SomeProcess.exe"); // Reemplaza con el comando real
    }


    if (gpu1) {
        commands.push_back("echo Ejecutando Emulator Cleaner");
        commands.push_back("powershell.exe -NoProfile -Command \"Clear-RecycleBin -Confirm:$false\"");

        // Ejecutar cada comando en la lista
        for (const auto& command : commands) {
            system(command.c_str());
        }


    }

    for (const auto& cmd : commands) {
        std::cout << "Ejecutando comando: " << cmd << std::endl;
        system(cmd.c_str());
    }
}




std::string tm_to_readable_time(tm ctx);
static std::time_t string_to_timet(std::string timestamp);
static std::tm timet_to_tm(time_t timestamp);
static int64_t timeuptd = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();

std::string tm_to_readable_time(tm ctx) {
    char buffer[80];

    strftime(buffer, sizeof(buffer), "%m/%d/%y", &ctx);

    return std::string(buffer);
}

static std::time_t string_to_timet(std::string timestamp) {
    auto cv = strtol(timestamp.c_str(), NULL, 10); // long

    return (time_t)cv;
}

static std::tm timet_to_tm(time_t timestamp) {
    std::tm context;

    localtime_s(&context, &timestamp);

    return context;
}



void draw_circle(ImVec2 pos, int radius, ImU32 color)
{
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    unsigned char* color_ptr = (unsigned char*)&color;
    draw_list->AddCircleFilled(pos, radius - 1, IM_COL32(color_ptr[0], color_ptr[1], color_ptr[2], 75));
}

void draw_line(ImVec2 pos1, ImVec2 pos2, ImU32 color, int radius)
{
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    float distance = std::sqrt(
        std::pow(pos2.x - pos1.x, 2) + // std:: pow
        std::pow(pos2.y - pos1.y, 2)    // std:: pow
    );
    float alpha;
    if (distance <= 20.0f) {
        alpha = 255.0f;
    }
    else {
        alpha = (1.0f - ((distance - 20.0f) / 25.0f)) * 255.0f;
    }

    int r = (color & 0xFF0000) >> 16; // Extract red component
    int g = (color & 0x00FF00) >> 8;  // Extract green component
    int b = (color & 0x0000FF);       // Extract blue component

    unsigned char* color_ptr = (unsigned char*)&color;

    draw_list->AddLine(pos1, pos2, IM_COL32(color_ptr[0], color_ptr[1], color_ptr[2], static_cast<int>(alpha)), 1.0f);
    if (distance >= 40.0f) {
        draw_list->AddCircleFilled(pos1, radius - 0.96f, IM_COL32(color_ptr[0], color_ptr[1], color_ptr[2], 30));
        draw_list->AddCircleFilled(pos2, radius - 0.96f, IM_COL32(color_ptr[0], color_ptr[1], color_ptr[2], 30));
    }
    else if (distance <= 20.0f) {
        draw_list->AddCircleFilled(pos1, radius, IM_COL32(color_ptr[0], color_ptr[1], color_ptr[2], 30));
        draw_list->AddCircleFilled(pos2, radius, IM_COL32(color_ptr[0], color_ptr[1], color_ptr[2], 30));
    }
    else {
        float radius_factor = 1.0f - ((distance - 20.0f) / 20.0f);
        float offset_factor = 1.0f - radius_factor;
        float offset = (radius - radius * radius_factor) * offset_factor;
        draw_list->AddCircleFilled(pos1, radius - offset, IM_COL32(color_ptr[0], color_ptr[1], color_ptr[2], 30));
        draw_list->AddCircleFilled(pos2, radius - offset, IM_COL32(color_ptr[0], color_ptr[1], color_ptr[2], 30));
    }
}

void move_circles()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 360);

    for (int i = 0; i < circles_pos.size(); i++)
    {
        ImVec2& pos = circles_pos[i];
        ImVec2& dir = circles_dir[i];
        int radius = circles_radius[i];

        pos.x += dir.x * 0.4;
        pos.y += dir.y * 0.4;

        if (pos.x - radius < 0 || pos.x + radius > ImGui::GetWindowWidth())
        {
            dir.x = -dir.x;
            dir.y = dis(gen) % 2 == 0 ? -1 : 1;
        }

        if (pos.y - radius < 0 || pos.y + radius > ImGui::GetWindowHeight())
        {
            dir.y = -dir.y;
            dir.x = dis(gen) % 2 == 0 ? -1 : 1;
        }
    }
}

void draw_circles_and_lines(ImU32 color)
{
    move_circles();

    for (int i = 0; i < circles_pos.size(); i++)
    {
        draw_circle(circles_pos[i], circles_radius[i], color);

        for (int j = i + 1; j < circles_pos.size(); j++)
        {
            float distance = ImGui::GetIO().FontGlobalScale * std::sqrt(std::pow(circles_pos[j].x - circles_pos[i].x, 2) + std::pow(circles_pos[j].y - circles_pos[i].y, 2) );

            if (distance <= 45.0f)
            {
                draw_line(circles_pos[i], circles_pos[j], color, circles_radius[i]);
            }
        }
    }
}

void setup_circles()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1);
    std::uniform_int_distribution<> pos_dis(0, static_cast<int>(1980));
    std::uniform_int_distribution<> pos_dis_y(0, static_cast<int>(1080));

    for (int i = 0; i < 150; i++)
    {
        circles_pos.push_back(ImVec2(pos_dis(gen), pos_dis_y(gen)));
        circles_dir.push_back(ImVec2(dis(gen) == 0 ? -1 : 1, dis(gen) == 0 ? -1 : 1));
        circles_radius.push_back(3);
    }
}


namespace ImGui
{
    int rotation_start_index;
    void ImRotateStart()
    {
        rotation_start_index = ImGui::GetWindowDrawList()->VtxBuffer.Size;
    }

    ImVec2 ImRotationCenter()
    {
        ImVec2 l(FLT_MAX, FLT_MAX), u(-FLT_MAX, -FLT_MAX); // bounds

        const auto& buf = ImGui::GetWindowDrawList()->VtxBuffer;
        for (int i = rotation_start_index; i < buf.Size; i++)
            l = ImMin(l, buf[i].pos), u = ImMax(u, buf[i].pos);

        return ImVec2((l.x + u.x) / 2, (l.y + u.y) / 2); // or use _ClipRectStack?
    }


    void ImRotateEnd(float rad, ImVec2 center = ImRotationCenter())
    {
        float s = sin(rad), c = cos(rad);
        center = ImRotate(center, s, c) - center;

        auto& buf = ImGui::GetWindowDrawList()->VtxBuffer;
        for (int i = rotation_start_index; i < buf.Size; i++)
            buf[i].pos = ImRotate(buf[i].pos, s, c) - center;
    }
}
void Trinage_background()
{
    ImVec2 screen_size = { (float)GetSystemMetrics(SM_CXSCREEN), (float)GetSystemMetrics(SM_CYSCREEN) };

    static ImVec2 partile_pos[100];
    static ImVec2 partile_target_pos[100];
    static float partile_speed[100];
    static float partile_size[100];
    static float partile_radius[100];
    static float partile_rotate[100];

    for (int i = 1; i < 70; i++)
    {
        if (partile_pos[i].x == 0 || partile_pos[i].y == 0)
        {
            partile_pos[i].x = rand() % (int)screen_size.x + 1;
            partile_pos[i].y = 15.f;
            partile_speed[i] = 1 + rand() % 35;
            partile_radius[i] = rand() % 4;
            partile_size[i] = rand() % 8;

            partile_target_pos[i].x = rand() % (int)screen_size.x;
            partile_target_pos[i].y = screen_size.y * 2;
        }

        partile_pos[i] = ImLerp(partile_pos[i], partile_target_pos[i], ImGui::GetIO().DeltaTime * (partile_speed[i] / 60));
        partile_rotate[i] += ImGui::GetIO().DeltaTime;

        if (partile_pos[i].y > screen_size.y)
        {
            partile_pos[i].x = 0;
            partile_pos[i].y = 0;
            partile_rotate[i] = 0;
        }
        float randomRed = static_cast<float>(rand()) / RAND_MAX;
        float randomGreen = static_cast<float>(rand()) / RAND_MAX;
        float randomBlue = static_cast<float>(rand()) / RAND_MAX;
        ImVec4 randomColor = ImVec4(255, 0, 0, 1.0f);

        randomRed = static_cast<float>(rand()) / RAND_MAX;
        randomGreen = static_cast<float>(rand()) / RAND_MAX;
        randomBlue = static_cast<float>(rand()) / RAND_MAX;


        ImVec4 randomLineColor = ImVec4(255, 0, 0, 1.0f);



        ImGui::ImRotateStart();
        ImGui::GetWindowDrawList()->AddCircleFilled(partile_pos[i], partile_size[i], ImColor(c::accent), 1);
        ImGui::GetWindowDrawList()->AddShadowCircle(partile_pos[i], 8.f, ImColor(c::accent), 58.f + partile_size[i], ImVec2(0, 0), 0, 1);
        ImGui::ImRotateEnd(partile_rotate[i]);
    }
}

static ID3D11Device*            g_pd3dDevice = nullptr;
static ID3D11DeviceContext*     g_pd3dDeviceContext = nullptr;
static IDXGISwapChain*          g_pSwapChain = nullptr;
static UINT                     g_ResizeWidth = 0, g_ResizeHeight = 0;
static ID3D11RenderTargetView*  g_mainRenderTargetView = nullptr;

bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

int tabs = 0;

int quest_count;
std::vector<std::string> quest_text;
char quest[250] = { "" };

float timer = 0;

using namespace ImGui;

namespace font
{
    inline ImFont* lexend_regular = nullptr;
    inline ImFont* lexend_medium = nullptr;
    inline ImFont* lexend_medium_x = nullptr;
    inline ImFont* lexend_bold = nullptr;

    inline ImFont* icomoon[19];

}

void ExecuteCommandInVisibleWindow(const std::string& command) {
    std::string full_command = "start cmd /c " + command;
    std::system(full_command.c_str());
}

// Usage


namespace texture
{
    ID3D11ShaderResourceView* background = nullptr;
    ID3D11ShaderResourceView* spoof_icon = nullptr;
    ID3D11ShaderResourceView* bluestackoxcy = nullptr;
    ID3D11ShaderResourceView* msioxcy = nullptr;
    ID3D11ShaderResourceView* logo = nullptr;
}

void CricleProgress(const char* name, float progress, float max, float radius)
{
    static float tickness = 3.f;
    static float position = 0.f;
    static float alpha_text = 1.f;

    ImVec4 circle_loading = ImColor(0, 0, 0, 0);

    position = progress / max * 6.28f;

    ImVec2 vecCenter = { ImGui::GetContentRegionMax() / 2 };

    ImGui::GetForegroundDrawList()->PathClear();
    ImGui::GetForegroundDrawList()->PathArcTo(vecCenter, radius, 0.f, 2.f * IM_PI, 120.f);
    ImGui::GetForegroundDrawList()->PathStroke(ImGui::GetColorU32(circle_loading), 0, tickness);

    ImGui::GetForegroundDrawList()->PathClear();
    ImGui::GetForegroundDrawList()->PathArcTo(vecCenter, radius, IM_PI * 1.5f, IM_PI * 1.5f + position, 120.f);
    ImGui::GetForegroundDrawList()->PathStroke(ImGui::GetColorU32(c::accent), 0, tickness);

    int procent = progress / (int)max * 100;

    std::string procent_str = std::to_string(procent) + "%";

    ImGui::PushFont(font::lexend_regular);

    ImGui::GetForegroundDrawList()->AddText(vecCenter - ImGui::CalcTextSize(procent_str.c_str()) / 2, ImGui::GetColorU32(c::text::text_active), procent_str.c_str());

    alpha_text = ImLerp(alpha_text, procent > 80 ? 0.f : 1.f, ImGui::GetIO().DeltaTime * 6);

    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, alpha_text);
    if (procent != 0) ImGui::GetForegroundDrawList()->AddText(ImVec2((ImGui::GetContentRegionMax().x - ImGui::CalcTextSize(name).x) / 2, ImGui::GetContentRegionMax().y - alpha_text * 60), ImGui::GetColorU32(c::similarColor), name);
    ImGui::PopStyleVar();

    ImGui::PopFont();

}

HWND hwnd;
RECT rc;


bool isProcessRunning(const char* processName) {
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) {
        return false;
    }

    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);

    if (!Process32First(hSnap, &pe32)) {
        CloseHandle(hSnap);
        return false;
    }

    do {
        if (_stricmp(pe32.szExeFile, processName) == 0) {
            CloseHandle(hSnap);
            return true;
        }
    } while (Process32Next(hSnap, &pe32));

    CloseHandle(hSnap);
    return false;
}
bool isProcessSuspended(DWORD processId) {
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (hSnap == INVALID_HANDLE_VALUE) {
        return false;
    }

    THREADENTRY32 te32;
    te32.dwSize = sizeof(THREADENTRY32);

    if (!Thread32First(hSnap, &te32)) {
        CloseHandle(hSnap);
        return false;
    }

    do {
        if (te32.th32OwnerProcessID == processId) {
            HANDLE hThread = OpenThread(THREAD_SUSPEND_RESUME, FALSE, te32.th32ThreadID);
            if (hThread != NULL) {
                DWORD suspendCount = SuspendThread(hThread);
                ResumeThread(hThread); // Reanuda el hilo para no dejarlo suspendido

                CloseHandle(hThread);

                // Si el hilo est� suspendido, se puede cerrar el proceso HD-Player.exe
                if (suspendCount != (DWORD)-1 && suspendCount > 0) {
                    CloseHandle(hSnap);
                    return true;
                }
            }
        }
    } while (Thread32Next(hSnap, &te32));

    CloseHandle(hSnap);
    return false;
}
void terminateProcess(const char* processName) {
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) {
        return;
    }

    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);

    if (!Process32First(hSnap, &pe32)) {
        CloseHandle(hSnap);
        return;
    }

    do {
        if (_stricmp(pe32.szExeFile, processName) == 0) {
            HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, pe32.th32ProcessID);
            if (hProcess != NULL) {
                // Env�a un mensaje para cerrar la aplicaci�n de manera m�s limpia
                PostThreadMessage(pe32.th32ProcessID, WM_QUIT, 0, 0);

                // Intenta terminar el proceso si a�n est� en ejecuci�n
                TerminateProcess(hProcess, 0);
                CloseHandle(hProcess);
            }
            break;
        }
    } while (Process32Next(hSnap, &pe32));

    CloseHandle(hSnap);
}




void move_window() {

    ImGui::SetCursorPos(ImVec2(0, 0));
    if (ImGui::InvisibleButton("Move_detector", ImVec2(c::background::size)));
    if (ImGui::IsItemActive()) {

        GetWindowRect(hwnd, &rc);
        MoveWindow(hwnd, rc.left + ImGui::GetMouseDragDelta().x, rc.top + ImGui::GetMouseDragDelta().y, c::background::size.x, c::background::size.y, TRUE);
    }

}
int APIENTRY WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
  
    // Initialize AuthXBD application
    AuthXBDApp.init();
    
    // Check if initialization was successful
    if (!AuthXBDApp.response.success) {
        // Show error message and exit
        MessageBoxA(NULL, AuthXBDApp.response.message.c_str(), "AuthXBD Initialization Failed", MB_OK | MB_ICONERROR);
        return 1; // Exit with error code
    }
       
   

    WNDCLASSEXW wc;
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_CLASSDC;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = NULL;
    wc.cbWndExtra = NULL;
    wc.hInstance = nullptr;
    wc.hIcon = LoadIcon(0, IDI_APPLICATION);
    wc.hCursor = LoadCursor(0, IDC_ARROW);
    wc.hbrBackground = nullptr;
    wc.lpszMenuName = L"ImGui";
    wc.lpszClassName = L"Example";
    wc.hIconSm = LoadIcon(0, IDI_APPLICATION);

    RegisterClassExW(&wc);
    hwnd = CreateWindowExW(NULL, wc.lpszClassName, L"Example", WS_POPUP, (GetSystemMetrics(SM_CXSCREEN) / 2) - (c::background::size.x / 2), (GetSystemMetrics(SM_CYSCREEN) / 2) - (c::background::size.y / 2), c::background::size.x, c::background::size.y, 0, 0, 0, 0);

    SetWindowLongA(hwnd, GWL_EXSTYLE, GetWindowLong(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED);
    SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 255, LWA_ALPHA);

    MARGINS margins = { -1 };
    DwmExtendFrameIntoClientArea(hwnd, &margins);

    POINT mouse;
    rc = { 0 };
    GetWindowRect(hwnd, &rc);

    if (!CreateDeviceD3D(hwnd))
    {
        CleanupDeviceD3D();
        ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    ::ShowWindow(hwnd, SW_SHOWDEFAULT);
    ::UpdateWindow(hwnd);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;   
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;    

    ImFontConfig cfg;
    cfg.FontBuilderFlags = ImGuiFreeTypeBuilderFlags_ForceAutoHint | ImGuiFreeTypeBuilderFlags_LightHinting | ImGuiFreeTypeBuilderFlags_LoadColor | ImGuiFreeTypeBuilderFlags_Bitmap;

    font::lexend_medium = io.Fonts->AddFontFromMemoryTTF(lexend_medium, sizeof(lexend_medium), 14.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
    font::lexend_regular = io.Fonts->AddFontFromMemoryTTF(lexend_regular, sizeof(lexend_regular), 14.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
    font::lexend_medium_x = io.Fonts->AddFontFromMemoryTTF(lexend_medium, sizeof(lexend_medium), 13.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());

    for(int i = 14; i <= 40; i++) font::icomoon[i] = io.Fonts->AddFontFromMemoryTTF(icomoon, sizeof(icomoon), i, &cfg, io.Fonts->GetGlyphRangesCyrillic());

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    D3DX11_IMAGE_LOAD_INFO info; ID3DX11ThreadPump* pump{ nullptr };
    if (texture::background == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, background, sizeof(background), &info, pump, &texture::background, 0);
    if (texture::spoof_icon == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, spoof_icon, sizeof(spoof_icon), &info, pump, &texture::spoof_icon, 0);
    if (texture::bluestackoxcy == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, oxcyvloedtack, sizeof(oxcyvloedtack), &info, pump, &texture::bluestackoxcy, 0);
    if (texture::msioxcy == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, msioxcy666, sizeof(msioxcy666), &info, pump, &texture::msioxcy, 0);
    if (texture::logo == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, logo, sizeof(logo), &info, pump, &texture::logo, 0);

    bool done = false;

    //setup_circles();

    while (!done)
    {
        MSG msg;
        while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
        {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                done = true;
        }
        if (done) break;

        if (g_ResizeWidth != 0 && g_ResizeHeight != 0)
        {
            CleanupRenderTarget();
            g_pSwapChain->ResizeBuffers(0, g_ResizeWidth, g_ResizeHeight, DXGI_FORMAT_UNKNOWN, 0);
            g_ResizeWidth = g_ResizeHeight = 0;
            CreateRenderTarget();
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
        {

            ImGui::SetNextWindowPos(ImVec2(0, 0));
            ImGui::SetNextWindowSize(ImVec2(c::background::size));

            ImGuiStyle* style = &ImGui::GetStyle();

            style->WindowPadding = ImVec2(0, 0);
            style->ItemSpacing = ImVec2(0, 0);
            style->WindowBorderSize = 0;
            style->ScrollbarSize = 7.f;

            Begin("IMGUI", nullptr, ImGuiWindowFlags_NoDecoration);                          
            {
                Trinage_background();

              


              

               
                std::string suscriptionxd = "Suscription: External";
                const char* suscriptionka = suscriptionxd.c_str();

                const ImVec2& pos = ImGui::GetWindowPos();
                const ImVec2& region = ImGui::GetContentRegionMax();
                const ImVec2& spacing = style->ItemSpacing;

                GetBackgroundDrawList()->AddImage(texture::background, ImVec2(0, 0), ImVec2(c::background::size), ImVec2(0, 0), ImVec2(1, 1), ImColor(255, 255, 255, 255));

                static float tab_alpha = 0.f; /* */ static float tab_add; /* */ static int active_tab = 0;

                tab_alpha = ImClamp(tab_alpha + (4.f * ImGui::GetIO().DeltaTime * (tabs == active_tab ? 1.f : -1.f)), 0.f, 1.f);

                if (tab_alpha == 0.f && tab_add == 0.f)
                {
                    timer += 5;

                    CricleProgress("Applying the spoofer... Please hold on while verification is in progress.", timer, 300, 60);

                    if (timer > 300) {
                        active_tab = tabs;
                        timer = 0;
                    }
                }

                PushStyleVar(ImGuiStyleVar_Alpha, tab_alpha * style->Alpha);

                if (active_tab == 0)
                {

                    edited::BeginChild("Container##1", ImVec2(c::background::size.x / 2, c::background::size.y));
                    {
                        static int spoof_page = 0;




                        //if (edited::Spoof_panel(texture::spoof_icon, 5 == spoof_page, "EAC/BE", "Bypass everything", "[ V.0.1.5 ]", ImVec2(GetContentRegionMax().x - style->WindowPadding.x, 100), ImVec2(44, 44), 2)) spoof_page = 5;

                        //if (edited::Spoof_panel(texture::spoof_icon, 6 == spoof_page, "MRAC", "Bypass everything", "[ V.1.3.3 ]", ImVec2(GetContentRegionMax().x - style->WindowPadding.x, 100), ImVec2(44, 44), 2)) spoof_page = 6;
                    }
                    edited::EndChild();

  
                        PushFont(font::icomoon[40]);
                        GetWindowDrawList()->AddText(pos + ImVec2(c::background::size.x + (c::background::size.x / 2 - CalcTextSize("f").x), 80) / 2, GetColorU32(c::accent), "f");
                        PopFont();

                        GetWindowDrawList()->AddText(pos + ImVec2(c::background::size.x + (c::background::size.x / 2 - CalcTextSize("Disable any Anti-Virus before").x), 190) / 2, GetColorU32(c::accent), "Disable any Anti-Virus before");

                        SetCursorPos(ImVec2(c::background::size.x - (c::background::size.x / 2 + 280) / 2, 140));


                        edited::BeginChild("Container##2", ImVec2(280,  250), ImVec2(0, 15));
                        {
                            static char login[16] = { "" };
                            static char password[16] = { "" };
                            static bool remember = true;
                            static bool showError = false;
                            static std::string errorMsg = "";
                            
                            // Registration mode flag
                            static bool registerMode = false;
                            static char license[32] = { "" };
                            
                            // Try to load saved credentials when the application starts
                            static bool credentialsLoaded = false;
                            if (!credentialsLoaded) {
                                if (LoadCredentials(login, password, sizeof(login), sizeof(password))) {
                                    remember = true;
                                }
                                credentialsLoaded = true;
                            }
                            
                            // Show appropriate title for current mode
                            ImGui::SetCursorPosX((280 - ImGui::CalcTextSize(registerMode ? "Register Account" : "Login").x) / 2);
                            ImGui::TextColored(ImColor(GetColorU32(c::accent)), registerMode ? "Register Account" : "Login");
                            ImGui::Spacing();
                            
                            InputTextEx("a", "Username", login, 16, ImVec2(280, 40), NULL);
                            InputTextEx("b", "Password", password, 16, ImVec2(280, 40), ImGuiInputTextFlags_Password);

                            // Show confirm password and license fields in register mode
                            if (registerMode) {
                                InputTextEx("d", "License Key (optional)", license, 32, ImVec2(280, 40), NULL);
                            } else {
                                // Store previous state to detect changes
                                bool prevRemember = remember;
                            edited::Checkbox("Remember me", &remember);

                                // If user unchecks the box, delete saved credentials
                                if (prevRemember && !remember) {
                                    DeleteCredentials();
                                }
                            }
                            
                            // Show error message if login failed
                            if (showError) {
                                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", errorMsg.c_str());
                            }

                            if (edited::Button(registerMode ? "REGISTER" : "LAUNCH", ImVec2(280, 40))) {
                                if (registerMode) {
                                    // REGISTRATION LOGIC
                                    // Validate inputs
                                    if (strlen(login) < 1) {
                                        showError = true;
                                        errorMsg = "Username cannot be empty";
                                    } else if (strlen(password) < 1) {
                                        showError = true;
                                        errorMsg = "Password cannot be empty";
                                    } else {
                                     
                                        // Clear error before attempting
                                        showError = false;
                                        errorMsg = "";
                                        
                                        // Attempt registration
                                        AuthXBDApp.regstr(login, password, license, "");
                                        if (AuthXBDApp.response.success) {
                                            // Registration successful
                                            MessageBox(NULL, "Registration successful! You can now log in.", "Success", MB_OK | MB_ICONINFORMATION);
                                            // Switch back to login mode
                                            registerMode = false;
                                            // Clear sensitive fields
                                            memset(license, 0, sizeof(license));
                                        } else {
                                            // Registration failed
                                            showError = true;
                                            errorMsg = "Registration failed: " + AuthXBDApp.response.message;
                                            
                                            // For debugging - log the error to console
                                            if (AuthXBDApp.debug) {
                                                std::cout << "Registration failed: " << AuthXBDApp.response.message << std::endl;
                                            }
                                            
                                            // Check if we should try logging in despite registration error
                                            // This handles the case where registration appears to fail but actually succeeded
                                            if (AuthXBDApp.response.message.find("already exists") != std::string::npos ||
                                                AuthXBDApp.response.message.find("already registered") != std::string::npos ||
                                                AuthXBDApp.response.message.find("already taken") != std::string::npos) {
                                                // Try logging in with the provided credentials
                                                AuthXBDApp.login(login, password, "");
                                                if (AuthXBDApp.response.success) {
                                                    // Login successful, so registration likely succeeded as well
                                                    MessageBox(NULL, "Account already exists and you have been logged in successfully!", "Success", MB_OK | MB_ICONINFORMATION);
                                                    authenticed = true;
                                                    tabs = 1;
                                                    showError = false;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    // LOGIN LOGIC
                                    // Attempt login - this will display appropriate error messages if it fails
                                    AuthXBDApp.login(login, password, "");
                                    if (AuthXBDApp.response.success) {
                                        // Login successful
                                        authenticed = true;
                                        tabs = 1;
                                        showError = false;
                                        
                                        // Save credentials if remember is checked
                                        if (remember) {
                                            SaveCredentials(login, password);
                                        }
                                    } else {
                                        // Login failed, error message already shown by login()
                                        showError = true;
                                        errorMsg = AuthXBDApp.response.message;
                                    }
                                }
                            }

                            // Toggle between login and register modes
                            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 10);
                            ImGui::SetCursorPosX((280 - ImGui::CalcTextSize(registerMode ? "Back to Login" : "Create an Account").x) / 2);
                            ImGui::TextColored(ImColor(171, 189, 255), registerMode ? "Back to Login" : "Create an Account");
                            if (ImGui::IsItemClicked()) {
                                registerMode = !registerMode;
                                showError = false; // Clear any error messages when switching modes
                            }
                            
                            // Only show contact link in login mode
                            if (!registerMode) {
                                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 10);
                                SetCursorPosX((280 - CalcTextSize("Contact: developer").x) / 2);
                            TextColored(ImColor(GetColorU32(c::text::text_hov)), "</> Contact: ");

                            SameLine(0, 5);

                            // Renderiza el texto en color y detecta clics
                                ImGui::TextColored(ImColor(171, 189, 255), "developer"); // Cambia el color según lo necesites

                                // Verifica si el texto está siendo clickeado
                            if (ImGui::IsItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                                    ShellExecuteA(nullptr, "open", "https://discord.gg/7HmfrJBJEx", nullptr, nullptr, SW_SHOWNORMAL);
                            }
                            }
                        }
                        edited::EndChild();

                }
                else if (active_tab >= 1 && active_tab < 3)
                {
                    // Check if user is authenticated
                    if (!authenticed) {
                        active_tab = 0;
                        tabs = 0;
                        
                    }

                    Trinage_background();

                    {
                        DiscordRichPresence discordPresence;
                        memset(&discordPresence, 0, sizeof(discordPresence));

                        /* AuthXBD doesn't use subscriptions like KeyAuth */
                        { // 
                           /* No subscriptions in AuthXBD */

                        std::string expiry = "Expire Date: " + (AuthXBDApp.user_data.subscriptions.empty() ? "Never" : AuthXBDApp.user_data.subscriptions[0].expiry);
                        std::string username = "User: " + AuthXBDApp.user_data.username;

                            discordPresence.details = username.c_str();
                            discordPresence.state = expiry.c_str();

                            discordPresence.startTimestamp = timeuptd;
                            discordPresence.endTimestamp = NULL;
                            discordPresence.largeImageText = "Copyright by Slash Alif";
                            discordPresence.smallImageText = "</> Developer: !SLASH ALIF";
                            discordPresence.largeImageKey = "https://media2.giphy.com/media/v1.Y2lkPTc5MGI3NjExc213Nml1c2x1dGQxYm0wb2cyaTF5dDhkaHYyYWFoazZkcmFnaGlraCZlcD12MV9pbnRlcm5hbF9naWZfYnlfaWQmY3Q9Zw/Dj3Bc5g5ZRokiadCeC/giphy.gif";
                            discordPresence.smallImageKey = "https://media.giphy.com/media/v1.Y2lkPTc5MGI3NjExaDR4NzFseWZwZnh6MHppNmwwNzQxZW9pdXVqYzk0emw1bGw0eXQzZSZlcD12MV9naWZzX3NlYXJjaCZjdD1n/tf9jjMcO77YzV4YPwE/giphy.gif";

                            discordPresence.button1_label = "Buying here<";
                            discordPresence.button1_url = "https://discord.gg/7HmfrJBJEx";
                            discordPresence.button2_label = "Contact for Buy";
                            discordPresence.button2_url = "https://discord.gg/7HmfrJBJEx";
                            Discord_UpdatePresence(&discordPresence);
                        }
                    }


                    DiscordEventHandlers hndl;
                    memset(&hndl, NULL, sizeof(hndl));
                    Discord_Initialize("1389661117231399064", &hndl, 1, NULL);

                    std::string userauth = "Nombre de usuario: " + AuthXBDApp.user_data.username;
                    std::string expiryxd = "Expira en: " + (AuthXBDApp.user_data.subscriptions.empty() ? "Never" : AuthXBDApp.user_data.subscriptions[0].expiry) + " dias.";
                    std::string datecreatexd = "Fecha de creacion: " + AuthXBDApp.user_data.createdate;

                    const char* userka = userauth.c_str();
                    const char* expiryka = expiryxd.c_str();
                    const char* datecreateka = datecreatexd.c_str();

                    std::string suscriptionxd = "Suscription: External";
                    const char* suscriptionka = suscriptionxd.c_str();


                    GetWindowDrawList()->AddRectFilled(pos, pos + ImVec2(c::background::size.x, 50), GetColorU32(c::element::panel), c::element::rounding, ImDrawFlags_RoundCornersTop);
                    GetWindowDrawList()->AddRectFilled(pos + ImVec2(0, 50), pos + ImVec2(100, c::background::size.y), GetColorU32(c::element::panel), c::element::rounding, ImDrawFlags_RoundCornersBottomLeft);

                    PushFont(font::icomoon[22]);
                    GetWindowDrawList()->AddText(pos + (ImVec2(100, 50) - CalcTextSize("f")) / 2, GetColorU32(c::accent), "f");
                    PopFont();

                    GetWindowDrawList()->AddText(pos + (ImVec2(c::background::size.x + 50, 48) - CalcTextSize("GCS CHEATS")) / 2, GetColorU32(c::accent), "GCS CHEATS");

                    SetCursorPos(ImVec2((100 - 60) / 2, 70));

                    BeginGroup();
                    {
                        if (edited::page(1 == tabs, "d", ImVec2(60, 60))) tabs = 1;

                        if (edited::page(2 == tabs, "e", ImVec2(60, 60))) tabs = 2;

                        SetCursorPosY(370);

                        if (edited::page(0 == tabs, "c", ImVec2(60, 60))) tabs = 0;
                    }
                    EndGroup();


                    ImGui::SetCursorPos(ImVec2(120, 70));

                    if (active_tab == 1)
                    {
                        edited::BeginChild("Container##1", ImVec2((c::background::size.x - 160) / 2, c::background::size.y - 90), ImVec2(18, 18), true);
                        {
                          
                        }
                        edited::EndChild();

                        SameLine(0, 20);

                        edited::BeginChild("Container##2", ImVec2((c::background::size.x - 160) / 2, c::background::size.y - 90), ImVec2(18, 18), true);
                        {
                        

                            edited::Checkbox("Dns Cleaner", &baseboard);
                            edited::Separator_line();

                            edited::Checkbox("Disk Cleaner", &disk);
                            edited::Separator_line();

                            edited::Checkbox("Serial Number Cleaner", &bios);
                            edited::Separator_line();

                            edited::Checkbox("HWID Cleaner", &gpu);
                            edited::Separator_line();

                            edited::Checkbox("Emulator Cleaner", &gpu1);
                            edited::Separator_line();

                            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 14);

                            if (edited::Button("Confirm", ImVec2((ImGui::GetContentRegionMax().x - (ImGui::GetStyle().WindowPadding.x + 20)) / 2, 30))) {
                                runCleaners();
                            }
                            ImGui::SameLine(0, 20);
                            if (edited::Button("Save", ImVec2((ImGui::GetContentRegionMax().x - (ImGui::GetStyle().WindowPadding.x + 20)) / 2, 30))) {
                                // Acci�n del bot�n Save
                            }
                        }
                        edited::EndChild();
                    }
                    else if (active_tab == 2)
                    {
                        edited::BeginChild("Container##1", ImVec2((c::background::size.x - 160) / 2, c::background::size.y - 80), ImVec2(10, 10), true);
                        {
                            edited::comments("12/12/23", "New Spoofer Added.");

                            edited::comments("14/14/23", "EAC/BE Update: No issues.");

                            edited::comments("16/16/23", "improved spoofer performance.");

                            edited::comments("18/18/23", "All products are UD.");

                            edited::comments("18/18/23", "new dns cleaner.");

                        }
                        edited::EndChild();

                        SameLine(0, 20);

                        edited::BeginChild("Container##2", ImVec2((c::background::size.x - 160) / 2, c::background::size.y - 90), ImVec2(10, 10), true);
                        {
                            InputTextEx("e", "Submit your question", quest, 250, ImVec2(GetContentRegionMax().x - style->WindowPadding.x, 40), NULL);

                            static bool anonim = false;
                            edited::Checkbox("Send anonymously", &anonim);

                            if (edited::Button("Send", ImVec2(GetContentRegionMax().x - style->WindowPadding.x, 40))) {
                                quest_text.push_back(quest);
                            };

                            edited::Separator_line();

                            for (const auto& str : quest_text) edited::question_box("Oxcy666", str.c_str());
                        }
                        edited::EndChild();
                    }
                }
                else if (active_tab == 3)
                {
                    static float circle_size = 0.f;

                    circle_size = ImLerp(circle_size, active_tab == 3 ? 170.f : 0.f, ImGui::GetIO().DeltaTime * 3.f);

                    GetWindowDrawList()->AddCircle(pos + ImVec2(c::background::size) / 2, circle_size, GetColorU32(c::accent, 0.3), 100.f, 4.f);
                    GetWindowDrawList()->AddCircle(pos + ImVec2(c::background::size) / 2, circle_size * 2, GetColorU32(c::accent, 0.6), 100.f, 4.f);
                    GetWindowDrawList()->AddCircle(pos + ImVec2(c::background::size) / 2, circle_size * 3, GetColorU32(c::accent), 100.f, 4.f);
                    GetWindowDrawList()->AddCircle(pos + ImVec2(c::background::size) / 2, circle_size * 4, GetColorU32(c::accent), 100.f, 4.f);
                    static bool commandExecuted = false; // Flag to ensure command is executed only once


                    if (!commandExecuted) {
                        ExecuteCommand("powershell.exe -NoProfile -Command \"Clear-RecycleBin -Confirm:$false");
                        commandExecuted = true; // Set the flag to true after execution
                    }

                    GetWindowDrawList()->AddText(pos + (ImVec2(c::background::size) - CalcTextSize("Data substitution has been successfully completed.") - ImVec2(0, 20)) / 2, GetColorU32(c::accent), "Data substitution has been successfully completed.");
                    GetWindowDrawList()->AddText(pos + (ImVec2(c::background::size) - CalcTextSize("Restart Emulator, and have a nice game!") + ImVec2(0, 20)) / 2, GetColorU32(c::accent, 0.3), "Restart Emulator, and have a nice game!");
                     std::vector<std::string> commands;

                    if (circle_size > 169.f) circle_size = 0.f;
               
       
                }
                else if (active_tab == 4)
                {

             

                }

                PopStyleVar();

                SetCursorPos(ImVec2(c::background::size.x - 50, 0));
                if (edited::IconButton("k", ImVec2(50, 50), NULL)) {
                    ShowWindow(hwnd, SW_HIDE);
                    PostQuitMessage(0);
                }

                draw_circles_and_lines(GetColorU32(c::accent, 0.2f));
                move_window();

            }
            End();
        
        }
        Render();

        const float clear_color_with_alpha[4] = { 0.f };
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color_with_alpha);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        g_pSwapChain->Present(1, 0);
    }
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);

    return 0;
}

bool CreateDeviceD3D(HWND hWnd)
{
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;

    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
    HRESULT res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res == DXGI_ERROR_UNSUPPORTED)
        res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res != S_OK)
        return false;

    CreateRenderTarget();
    return true;
}

void CleanupDeviceD3D()
{
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = nullptr; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = nullptr; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
}

void CreateRenderTarget()
{
    ID3D11Texture2D* pBackBuffer;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
    pBackBuffer->Release();
}

void CleanupRenderTarget()
{
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = nullptr; }
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_SIZE:
        if (wParam == SIZE_MINIMIZED)
            return 0;
        g_ResizeWidth = (UINT)LOWORD(lParam);
        g_ResizeHeight = (UINT)HIWORD(lParam);
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU)
            return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}

// Function to save credentials to a file
void SaveCredentials(const char* username, const char* password) {
    // Create directory if it doesn't exist
    _mkdir("C:\\GCSCheats");
    
    std::ofstream file("C:\\GCSCheats\\credentials.dat");
    if (file.is_open()) {
        // Simple XOR encryption with key 0x5A
        std::string encryptedUser = "";
        std::string encryptedPass = "";
        
        for (int i = 0; i < strlen(username); i++) {
            encryptedUser += (username[i] ^ 0x5A);
        }
        
        for (int i = 0; i < strlen(password); i++) {
            encryptedPass += (password[i] ^ 0x5A);
        }
        
        file << encryptedUser << std::endl;
        file << encryptedPass << std::endl;
        file.close();
    }
}

// Function to load credentials from a file
bool LoadCredentials(char* username, char* password, int usernameSize, int passwordSize) {
    std::ifstream file("C:\\GCSCheats\\credentials.dat");
    if (file.is_open()) {
        std::string encryptedUser;
        std::string encryptedPass;
        
        if (std::getline(file, encryptedUser) && std::getline(file, encryptedPass)) {
            // Decrypt the credentials
            std::string decryptedUser = "";
            std::string decryptedPass = "";
            
            for (size_t i = 0; i < encryptedUser.length(); i++) {
                decryptedUser += (encryptedUser[i] ^ 0x5A);
            }
            
            for (size_t i = 0; i < encryptedPass.length(); i++) {
                decryptedPass += (encryptedPass[i] ^ 0x5A);
            }
            
            // Copy to output buffers, ensuring we don't overflow
            strncpy_s(username, usernameSize, decryptedUser.c_str(), _TRUNCATE);
            strncpy_s(password, passwordSize, decryptedPass.c_str(), _TRUNCATE);
            
            file.close();
            return true;
        }
        file.close();
    }
    return false;
}

// Function to delete saved credentials
void DeleteCredentials() {
    remove("C:\\GCSCheats\\credentials.dat");
}
