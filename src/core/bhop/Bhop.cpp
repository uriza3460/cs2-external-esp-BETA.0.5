#include "Bhop.hpp"

#include <algorithm>
#include <chrono>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "config/Current.hpp"
#include "core/memory/Memory.hpp"
#include "core/offsets/Offsets.hpp"

namespace bhop {
    Controller& Controller::Get() {
        static Controller instance;
        return instance;
    }

    Controller::~Controller() {
        Stop();
    }

    void Controller::Start() {
        if (running_.exchange(true, std::memory_order_acq_rel))
            return;

        worker_ = std::thread(&Controller::WorkerLoop, this);
    }

    void Controller::Stop() {
        if (!running_.exchange(false, std::memory_order_acq_rel))
            return;

        if (worker_.joinable())
            worker_.join();
    }

    bool Controller::IsGameFocused() const {
        HWND fg = GetForegroundWindow();
        if (!fg)
            return false;

        HWND cs2 = FindWindowW(nullptr, L"Counter-Strike 2");
        if (cs2 && fg == cs2)
            return true;

        HWND sdl = FindWindowW(L"SDL_app", nullptr);
        return sdl && fg == sdl;
    }

    bool Controller::TryReadOnGround(bool& out_on_ground) const {
        // cs2-bhop-main -> client.dll + dwLocalPlayerPawn -> m_fFlags karşılığı.
        // Offsets.hpp içindeki gerçek isimlerle eşleştirip yorumları açabilirsin.
        (void)out_on_ground;
        return false;
    }

    void Controller::SendJumpTap() const {
        const UINT scan = MapVirtualKeyW(VK_SPACE, MAPVK_VK_TO_VSC);

        INPUT inputs[2]{};
        inputs[0].type = INPUT_KEYBOARD;
        inputs[0].ki.wScan = static_cast<WORD>(scan);
        inputs[0].ki.dwFlags = KEYEVENTF_SCANCODE;

        inputs[1].type = INPUT_KEYBOARD;
        inputs[1].ki.wScan = static_cast<WORD>(scan);
        inputs[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;

        SendInput(2, inputs, sizeof(INPUT));
    }

    void Controller::WorkerLoop() {
        bool prev_key_down = false;
        auto last_key_seen = std::chrono::steady_clock::now();
        bool hold_armed = false;

        while (running_.load(std::memory_order_acquire)) {
            if (!cfg::enabled || !cfg::bhop::menu_enabled) {
                prev_key_down = false;
                hold_armed = false;
                cfg::bhop::toggle_state = false;
                std::this_thread::sleep_for(std::chrono::milliseconds(15));
                continue;
            }

            if (!IsGameFocused()) {
                prev_key_down = false;
                hold_armed = false;
                if (cfg::bhop::mode == 0)
                    cfg::bhop::toggle_state = false;
                std::this_thread::sleep_for(std::chrono::milliseconds(15));
                continue;
            }

            const int key = cfg::bhop::key;
            const SHORT state = GetAsyncKeyState(key);
            const bool key_down = (state & 0x8000) != 0;
            const bool was_pressed = (state & 0x0001) != 0;
            const auto now = std::chrono::steady_clock::now();
            const int delay_ms = std::clamp(cfg::bhop::delay_ms, 12, 80);

            bool should_run = false;

            if (cfg::bhop::mode == 1) { // Toggle
                if ((key_down || was_pressed) && !prev_key_down)
                    cfg::bhop::toggle_state = !cfg::bhop::toggle_state;
                prev_key_down = key_down;
                should_run = cfg::bhop::toggle_state;
            }
            else { // Hold
                prev_key_down = false;
                if (key_down || was_pressed) {
                    hold_armed = true;
                    last_key_seen = now;
                }
                else if (hold_armed) {
                    const auto elapsed_ms =
                        std::chrono::duration_cast<std::chrono::milliseconds>(now - last_key_seen).count();
                    if (elapsed_ms > 180)
                        hold_armed = false;
                }
                cfg::bhop::toggle_state = hold_armed;
                should_run = hold_armed;
            }

            if (should_run) {
                bool on_ground = true;
                const bool has_flags = TryReadOnGround(on_ground);
                if (!has_flags || on_ground) {
                    SendJumpTap();
                    std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
                    continue;
                }
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(4));
        }
    }
}
