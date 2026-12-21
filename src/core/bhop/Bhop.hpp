#pragma once

#include <atomic>
#include <cstdint>
#include <thread>

namespace bhop {
    inline constexpr uint32_t FL_ONGROUND = (1u << 0);

    class Controller {
    public:
        static Controller& Get();

        void Start();
        void Stop();

    private:
        Controller() = default;
        ~Controller();

        Controller(const Controller&) = delete;
        Controller& operator=(const Controller&) = delete;

        void WorkerLoop();
        bool IsGameFocused() const;
        bool TryReadOnGround(bool& out_on_ground) const;
        void SendJumpTap() const;

        std::atomic<bool> running_{ false };
        std::thread worker_;
    };
}
