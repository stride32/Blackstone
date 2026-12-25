#include "window.hpp"

#include <event/event_bus.hpp>
#include <events/app_quit_event.hpp>
#include <events/window_resize_event.hpp>

namespace Blackstone {
    Window::Window(uint64_t width, uint64_t height, std::string title, HWND target, HINSTANCE hInstance, int nCmdShow) : width_(width), height_(height), handle_(nullptr), target_(target) {
        constexpr const char class_name[] = "Blackstone Window";

        WNDCLASS wc = {};
        wc.lpfnWndProc = window_proc;
        wc.hInstance = hInstance;
        wc.lpszClassName = class_name;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    
        RegisterClass(&wc);

        const DWORD exStyle = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW;

        handle_ = CreateWindowEx(
            exStyle,
            class_name,
            title.c_str(),
            WS_POPUP,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            static_cast<int>(width_),
            static_cast<int>(height_),
            target_,
            nullptr,
            hInstance,
            nullptr
        );

        if (handle_ == nullptr) {
            #ifdef DEBUG_
                std::cerr << "[WINDOW]: Failed to create HWND." << std::endl;
            #endif

            EventBus::publish(ApplicationQuitEvent{1});

            return;
        }

        if (!SetLayeredWindowAttributes(handle_, 0, 255, LWA_ALPHA)) {
            std::cerr << "[WINDOW]: Failed to initialize layered window."<< std::endl;
            return;
        }

        ShowWindow(handle_, nCmdShow);

        #ifdef DEBUG_
            std::cout << "[WINDOW]: Window created" << std::endl;
        #endif
    }

    Window::~Window() = default;

    void Window::update() {
        MSG msg{};
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT)
                break;

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        if (!IsWindow(target_)) {
            EventBus::publish(ApplicationQuitEvent{0});
            
            return;
        }

        if (!IsWindow(handle_)) {
            return;
        }

        HWND target = GetAncestor(target_, GA_ROOT);
        
        if (!target) {
            return;
        }

        if (IsIconic(target) || !IsWindowVisible(target)) {
            ShowWindow(handle_, false);
            return;
        }

        RECT rect{};

        if (!GetWindowRect(target, &rect)) {
            return;
        }

        const int width = rect.right - rect.left;
        const int height = rect.bottom - rect.top;

        SetWindowPos(handle_, nullptr, rect.left, rect.top, width, height, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);

        if (!IsWindowVisible(handle_)) {
            ShowWindow(handle_, SW_SHOWNOACTIVATE);
        }

        //Sleep(16);
    }

    void Window::render(const RenderBuffer* rendered) {

    }

    uint64_t Window::width() const noexcept {
        return width_;
    }

    uint64_t Window::height() const noexcept {
        return height_;
    }

    HWND Window::handle() const noexcept {
    return handle_;
    }

    LRESULT CALLBACK Window::window_proc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        switch (uMsg) {
            case WM_DESTROY:
                PostQuitMessage(0);

                #ifdef DEBUG_
                    std::cout << "[WINDOW]: Window closed" << std::endl;
                #endif

                EventBus::publish(ApplicationQuitEvent{0});

                return 0;

            case WM_SIZE:
                #ifdef DEBUG_
                    std::cout << "[WINDOW]: Window resized." << std::endl;
                #endif

                UINT width = LOWORD(lParam);
                UINT height = HIWORD(lParam);

                EventBus::publish(WindowResizeEvent{width, height});

                return 0;
        }
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
}