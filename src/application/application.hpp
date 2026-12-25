#pragma once

#include <renderer/window.hpp>
#include <renderer/device.hpp>
#include <renderer/swapchain.hpp>
#include <capture/capture.hpp>

namespace Blackstone {
    class Application final {
    public:
        Application(HINSTANCE hInstance, int nCmdShow);
        ~Application();

        void run();

    private:
        bool running_;

        HWND target_window_;

        std::unique_ptr<Window> window_;
        std::unique_ptr<Device> device_;
        std::unique_ptr<Swapchain> swapchain_;
        std::unique_ptr<Capture> capture_;
    };
}