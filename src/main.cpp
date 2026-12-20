/*
    This project is licensed under CC BY-NC 4.0
    https://creativecommons.org/licenses/by-nc/4.0*

    You are free to:
- Share: Copy and redistribute the material in any medium or format.
- Adapt: Remix, transform, and build upon the material*

    Under the following terms:
- Attribution: You must give appropriate credit, provide a link to the original source repository, and indicate if changes were made.
- Non-Commercial: You may not use the material for commercial purposes*

    You are not allowed to:
- Sell: This license forbids selling original or modified material for commercial purposes.
- Sublicense: This license forbids sublicensing original or modified material.

    © Copyright by IMXNOOBX (https://github.com/IMXNOOBX) and contributors.
    See https://github.com/IMXNOOBX/cs2-external-esp/-/blob/main/LICENSE for full details.

    Changes: added DisableThrottling() to stop Windows from throttling the
    process while it is in the background (timer resolution + EcoQoS).
*/

#include <algorithm>
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

#include "config/Current.hpp"
#include "updater/Updater.hpp"
#include "core/engine/Engine.hpp"
#include "gui/renderer/Renderer.hpp"

#include <external/exception.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <timeapi.h>
#pragma comment(lib, "winmm.lib")

namespace {
    std::atomic<bool> g_bhop_running{ false };
    std::thread g_bhop_thread;

    bool IsTargetGameFocused()
    {
        HWND fg = GetForegroundWindow();
        if (!fg)
            return false;

        HWND cs2 = FindWindowW(nullptr, L"Counter-Strike 2");
        if (cs2 && fg == cs2)
            return true;

        HWND sdl = FindWindowW(L"SDL_app", nullptr);
        return sdl && fg == sdl;
    }

    void SendJumpTap(int vk_code)
    {
        const UINT vk = static_cast<UINT>(vk_code);
        const UINT scan = MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);

        DWORD flags_down = KEYEVENTF_SCANCODE;
        DWORD flags_up = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;

        if (vk == VK_INSERT || vk == VK_DELETE || vk == VK_HOME || vk == VK_END ||
            vk == VK_PRIOR || vk == VK_NEXT || vk == VK_LEFT || vk == VK_RIGHT ||
            vk == VK_UP || vk == VK_DOWN || vk == VK_RCONTROL || vk == VK_RMENU)
        {
            flags_down |= KEYEVENTF_EXTENDEDKEY;
            flags_up |= KEYEVENTF_EXTENDEDKEY;
        }

        INPUT inputs[2]{};
        inputs[0].type = INPUT_KEYBOARD;
        inputs[0].ki.wScan = static_cast<WORD>(scan);
        inputs[0].ki.dwFlags = flags_down;

        inputs[1].type = INPUT_KEYBOARD;
        inputs[1].ki.wScan = static_cast<WORD>(scan);
        inputs[1].ki.dwFlags = flags_up;

        SendInput(2, inputs, sizeof(INPUT));
    }

    void BhopWorker()
    {
        bool prev_toggle_down = false;
        auto last_key_seen = std::chrono::steady_clock::now();

        while (g_bhop_running.load(std::memory_order_relaxed))
        {
            if (!cfg::enabled || !cfg::bhop::menu_enabled)
            {
                cfg::bhop::toggle_state = false;
                prev_toggle_down = false;
                std::this_thread::sleep_for(std::chrono::milliseconds(15));
                continue;
            }

            if (!IsTargetGameFocused())
            {
                if (cfg::bhop::mode == 0)
                    cfg::bhop::toggle_state = false;
                std::this_thread::sleep_for(std::chrono::milliseconds(15));
                continue;
            }

            const int key = cfg::bhop::key;
            const bool key_down = (GetAsyncKeyState(key) & 0x8000) != 0;
            const auto now = std::chrono::steady_clock::now();

            if (key_down)
                last_key_seen = now;

            const auto elapsed_ms =
                std::chrono::duration_cast<std::chrono::milliseconds>(now - last_key_seen).count();

            const int delay_ms = std::clamp(cfg::bhop::delay_ms, 12, 100);

            if (cfg::bhop::mode == 1) // Toggle
            {
                if (key_down && !prev_toggle_down)
                    cfg::bhop::toggle_state = !cfg::bhop::toggle_state;
                prev_toggle_down = key_down;

                if (cfg::bhop::toggle_state)
                {
                    SendJumpTap(key);
                    std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
                    continue;
                }
            }
            else // Hold
            {
                // Başka tuşlara (W/A/S/D) basıldığında anlık düşmeleri tolere et
                const bool hold_active = key_down || (elapsed_ms <= 140);
                cfg::bhop::toggle_state = hold_active;

                if (hold_active)
                {
                    SendJumpTap(key);
                    std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
                    continue;
                }
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }
}

// Windows 10/11 throttles background processes (15.6 ms timer ticks, EcoQoS
// efficiency mode). That limits the main loop to ~40-60 iterations per second
// whenever the game is focused instead of this application.
static void DisableThrottling()
{
    // 1) Request 1 ms timer resolution so Sleep()/waits are precise
    if (timeBeginPeriod(1) != TIMERR_NOERROR)
        LOGF(WARNING, "Could not set timer resolution to 1 ms");

    // 2) Opt out of power throttling (EcoQoS) and keep the timer request honoured in background
    PROCESS_POWER_THROTTLING_STATE state{};
    state.Version     = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
    state.ControlMask = PROCESS_POWER_THROTTLING_EXECUTION_SPEED |
                        PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION;
    state.StateMask   = 0; // 0 = throttling disabled

    if (!SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &state, sizeof(state)))
        LOGF(WARNING, "Could not disable process power throttling");
}

int main()
{
    c_exception_handler::setup();

    LogHelper::Init();

    LOGF(INFO, "Compiled {}, Welcome to cs2-external-esp-recode!", __TIMESTAMP__);

    // Needs to be ran as ADMINISTRATOR
    if (!SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS))
        LOGF(WARNING, "Could not set application process priority to HIGH");

    DisableThrottling();

    if (!Updater::Init() || !Updater::Process()) {
        LOGF(FATAL, "Updater failed to run, the application has not verified its status, execution its not recommended");
        LOGF(INFO, "Press any key to ignore and continue execution...");
        std::cin.get();
    }

    if (!Engine::Init()) {
        LOGF(FATAL, "Engine failed to initialize, cannot continue execution");
        goto exit;
    }

    if (!Renderer::Init()) {
        LOGF(FATAL, "Renderer failed to initialize, cannot continue execution");
        goto exit;
    }

    LOGF(INFO, "Everything setup and ready, just... make sure you are not in \"Full Screen\"!");

    g_bhop_running.store(true, std::memory_order_relaxed);
    g_bhop_thread = std::thread(BhopWorker);

    // Locking
    Renderer::Thread();

exit:
    g_bhop_running.store(false, std::memory_order_relaxed);
    if (g_bhop_thread.joinable())
        g_bhop_thread.join();

    timeEndPeriod(1);
    LOGF(INFO, "Thats it, im done, hope you had a great time!");
    LogHelper::Destroy();
    std::cin.get();
}
