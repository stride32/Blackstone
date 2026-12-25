#pragma once

#include <pch.hpp>

#include "render_buffer.hpp"

namespace Blackstone {
    class Window final {
    public:
        Window(uint64_t width, uint64_t height, std::string title, HWND target, HINSTANCE hInstance, int nCmdShow);
        ~Window();

        void update();
        void render(const RenderBuffer* rendered);

        uint64_t width() const noexcept;
        uint64_t height() const noexcept;
        HWND handle() const noexcept;

    private:
        static LRESULT CALLBACK window_proc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam); 

        uint64_t width_;
        uint64_t height_;

        HWND handle_;
        HWND target_;
    };
}