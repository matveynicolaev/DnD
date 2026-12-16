#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <d3d11.h>
#include <tchar.h>

#pragma comment(lib, "d3d11.lib")

#include <vector>
#include <string>
#include <cstring>
#include "Player.h"
#include "Evil.h"
#include "CharacterFactory.h"
#include "EventBus.h"
#include "SessionTracker.h"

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

int main(int, char**)
{
    WNDCLASSEXW wc = {
        sizeof(wc), CS_CLASSDC, WndProc, 0L, 0L,
        GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr,
        L"DndImGuiClass", nullptr
    };
    ::RegisterClassExW(&wc);
    HWND hwnd = ::CreateWindowW(
        wc.lpszClassName, L"Dnd — Редактор персонажа (Dear ImGui + DirectX 11)",
        WS_OVERLAPPEDWINDOW, 100, 100, 1280, 800,
        nullptr, nullptr, wc.hInstance, nullptr
    );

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

    io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\arial.ttf", 16.0f, nullptr, io.Fonts->GetGlyphRangesCyrillic());

    ImGui::StyleColorsDark();

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    ImVec4 clear_color = ImVec4(0.18f, 0.22f, 0.28f, 1.00f);

    Player player;
    player.Create(CreateCharacter(HeroType::Warrior));

    char characterName[64] = "Hero";
    int characterClass = 0; // 0 = Warrior, 1 = Wizard, 2 = Paladin
    int level = 1;
    int health = 100;
    int stamina = 75;
    float speed = 5.0f;
    bool showStatistics = true;

    std::vector<std::string> eventLog;
    auto addLog = [&](const std::string& msg) {
        eventLog.push_back(msg);
        if (eventLog.size() > 20)
        {
            eventLog.erase(eventLog.begin());
        }
    };

    if (NPC* hero = player.GetCharacter())
    {
        hero->SetName(characterName);
        hero->SetLvl(level);
        hero->SetHealth(health);
    }
    addLog("Игра Dnd запущена");

    EventBus eventBus;
    SessionTracker tracker;
    tracker.Bind(eventBus);

    eventBus.Subscribe(EventType::LevelUp, [&](const GameEventData& e) {
        addLog("[LVL UP] " + e.actorName + " достиг уровня " + std::to_string(e.value));
    });
    eventBus.Subscribe(EventType::EnemyDefeated, [&](const GameEventData& e) {
        addLog("[ПОБЕДА] Повержен враг: " + e.actorName);
    });

    bool done = false;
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
        if (done)
            break;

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

        NPC* hero = player.GetCharacter();
        const char* classNames[] = { "Warrior", "Wizard", "Paladin" };

        // --- ОКНО 1: Главный редактор ---
        ImGui::Begin("Character Editor");

        if (ImGui::InputText("Name", characterName, IM_ARRAYSIZE(characterName)))
        {
            if (hero)
                hero->SetName(characterName);
        }

        if (ImGui::Combo("Class", &characterClass, classNames, IM_ARRAYSIZE(classNames)))
        {
            player.Create(CreateCharacter(static_cast<HeroType>(characterClass + 1)));
            hero = player.GetCharacter();
            if (hero)
            {
                hero->SetName(characterName);
                hero->SetLvl(level);
                hero->SetHealth(health);
            }
            addLog(std::string("Выбран класс: ") + classNames[characterClass]);
        }

        if (ImGui::InputInt("Level", &level))
        {
            if (level < 1)
                level = 1;
            if (hero)
                hero->SetLvl(level);
        }

        if (ImGui::SliderInt("Health", &health, 0, 100))
        {
            if (hero)
                hero->SetHealth(health);
        }

        ImGui::SliderInt("Stamina", &stamina, 0, 100);
        ImGui::InputFloat("Speed", &speed, 0.5f, 1.0f, "%.1f");

        ImGui::Checkbox("Show Statistics", &showStatistics);

        ImGui::Separator();

        if (ImGui::Button("Heal"))
        {
            health += 10;
            if (health > 100)
                health = 100;
            if (hero)
                hero->SetHealth(health);
            addLog("Heal: здоровье восстановлено (+10)");
        }
        ImGui::SameLine();
        if (ImGui::Button("Damage"))
        {
            if (hero)
            {
                addLog(TakeDamage(*hero, 15));
                health = static_cast<int>(hero->GetHealth());
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Reset"))
        {
            strcpy_s(characterName, "Hero");
            characterClass = 0;
            level = 1;
            health = 100;
            stamina = 75;
            speed = 5.0f;

            player.Create(CreateCharacter(HeroType::Warrior));
            hero = player.GetCharacter();
            if (hero)
            {
                hero->SetName(characterName);
                hero->SetLvl(level);
                hero->SetHealth(health);
            }
            tracker.Reset();
            addLog("Reset: сброс на начальные параметры");
        }

        if (ImGui::Button("Сразиться с Гоблином (Story)"))
        {
            unsigned int oldLvl = hero ? hero->GetLvl() : 1;
            Evil goblin("Гоблин-Разбойник", 14, 35, 2);

            for (const auto& entry : player.Fight(goblin))
            {
                addLog(entry);
            }

            if (hero)
            {
                health = static_cast<int>(hero->GetHealth());
                level = static_cast<int>(hero->GetLvl());

                if (goblin.GetHealth() == 0)
                {
                    eventBus.Publish(EventType::EnemyDefeated, { goblin.GetName(), 0, "" });
                }
                if (hero->GetLvl() > oldLvl)
                {
                    eventBus.Publish(EventType::LevelUp, { hero->GetName(), static_cast<int>(hero->GetLvl()), "" });
                }
            }
        }

        ImGui::Separator();

        if (ImGui::Button("Save (save.txt)"))
        {
            if (player.Save("save.txt"))
            {
                addLog("Успешно сохранено в save.txt");
            }
            else
            {
                addLog("[Ошибка]: Не удалось сохранить файл!");
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Load (save.txt)"))
        {
            if (player.Load("save.txt"))
            {
                hero = player.GetCharacter();
                if (hero)
                {
                    strcpy_s(characterName, hero->GetName().c_str());
                    characterClass = static_cast<int>(hero->GetClass()) - 1;
                    level = static_cast<int>(hero->GetLvl());
                    health = static_cast<int>(hero->GetHealth());
                }
                addLog("Персонаж загружен из save.txt");
            }
            else
            {
                addLog("[Ошибка]: Файл save.txt не найден или повреждён!");
            }
        }

        ImGui::Separator();

        ImGui::ColorEdit3("Background Color", (float*)&clear_color);

        if (level < 1) level = 1;
        if (health < 0) health = 0;
        if (health > 100) health = 100;
        if (stamina < 0) stamina = 0;
        if (stamina > 100) stamina = 100;
        if (speed < 0.0f) speed = 0.0f;
        if (speed > 20.0f) speed = 20.0f;

        if (hero)
        {
            hero->SetLvl(level);
            hero->SetHealth(health);
        }

        bool isAlive = (health > 0);

        ImGui::End();

        // --- ОКНО 2: Статистика персонажа ---
        if (showStatistics)
        {
            ImGui::Begin("Statistics", &showStatistics);

            ImGui::Text("Name: %s", characterName);
            ImGui::Text("Class: %s", classNames[characterClass]);
            ImGui::Text("Level: %d", level);
            if (hero)
            {
                ImGui::Text("Damage: %u | Armor: %u", hero->GetDamage(), hero->GetArmor());
            }

            ImGui::Separator();

            ImGui::Text("Health: %d / 100", health);
            ImGui::ProgressBar(health / 100.0f);

            ImGui::Text("Stamina: %d / 100", stamina);
            ImGui::ProgressBar(stamina / 100.0f);

            ImGui::Text("Speed: %.1f", speed);
            ImGui::Text("State: %s", isAlive ? "Alive" : "Defeated");

            ImGui::Separator();
            ImGui::Text("Сессия — Уровней получено: %u", tracker.GetLevelsGained());
            ImGui::Text("Сессия — Побеждено врагов: %u", tracker.GetEnemiesDefeated());

            ImGui::End();
        }

        // --- ОКНО 3: Журнал действий ---
        ImGui::Begin("Event Log");
                for (const auto& entry : eventLog)
        {
            ImGui::TextUnformatted(entry.c_str());
        }
        ImGui::End();

        // Рендеринг кадра DirectX 11
        ImGui::Render();
        const float clear_color_with_alpha[4] = {
            clear_color.x * clear_color.w,
            clear_color.y * clear_color.w,
            clear_color.z * clear_color.w,
            clear_color.w
        };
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
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
    HRESULT res = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags,
        featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain,
        &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext
    );
    if (res == DXGI_ERROR_UNSUPPORTED)
    {
        res = D3D11CreateDeviceAndSwapChain(
            nullptr, D3D_DRIVER_TYPE_WARP, nullptr, createDeviceFlags,
            featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain,
            &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext
        );
    }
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
    ID3D11Texture2D* pBackBuffer = nullptr;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    if (pBackBuffer)
    {
        g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
        pBackBuffer->Release();
    }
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