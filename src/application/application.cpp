#include "application.hpp"

#include <pch.hpp>
#include <event/event_bus.hpp>
#include <events/app_quit_event.hpp>
#include <utils/window_utils.hpp>

namespace Blackstone {
    Application::Application(HINSTANCE hInstance, int nCmdShow) {
        running_ = false;

        std::string target_process_name = "WindowsTerminal.exe";

        target_window_ = get_window_by_process(target_process_name);

        if (target_window_ == nullptr) {
            #ifdef DEBUG_
                std::cerr << "Failed to find target window: '" << target_process_name << "'." << std::endl;
            #endif

            return;
        }

        window_ = std::make_unique<Window>(1920, 1080, "Blackstone Window", target_window_, hInstance, nCmdShow);
        device_ = std::make_unique<Device>();
        swapchain_ = std::make_unique<Swapchain>(device_.get(), window_->width(), window_->height(), window_->handle());
        capture_ = std::make_unique<Capture>(device_.get());

        EventBus::subscribe<ApplicationQuitEvent>([this](const ApplicationQuitEvent& event) {
            running_ = false;
        });
    };

    Application::~Application() = default;

    void Application::run() {
        running_ = true;
        capture_->start(target_window_);

        while (running_) {
            window_->update();
            window_->render(nullptr);
        }

        capture_->stop();
    }
}