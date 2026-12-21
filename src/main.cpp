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

#include <iostream>

#include "config/Current.hpp"
#include "core/bhop/Bhop.hpp"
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
    struct BhopThreadGuard {
        ~BhopThreadGuard() {
            bhop::Controller::Get().Stop();
        }
    };
} // namespace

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

    {
        BhopThreadGuard bhop_guard;
        bhop::Controller::Get().Start();

        // Locking
        Renderer::Thread();
    }

exit:
    bhop::Controller::Get().Stop();
    timeEndPeriod(1);
    LOGF(INFO, "Thats it, im done, hope you had a great time!");
    LogHelper::Destroy();
    std::cin.get();
}
