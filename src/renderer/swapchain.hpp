#pragma once

#include <pch.hpp>

#include <renderer/device.hpp>

namespace Blackstone {
    class Swapchain final {
    public:
        Swapchain(Device* device, uint64_t width, uint64_t height, HWND hwnd);
        ~Swapchain();

        ComPtr<IDXGISwapChain1> swapchain() const noexcept;

    private:
        bool create_swapchain();
        bool create_resources();
        void destroy_resources();
        bool resize();

        HWND hwnd_;

        uint64_t width_ = 0;
        uint64_t height_ = 0;

        Device* device_ = nullptr;

        ComPtr<IDXGISwapChain1> swapchain_ = nullptr;
        ComPtr<ID3D11Texture2D> back_buffer_ = nullptr;
        ComPtr<ID3D11RenderTargetView> render_target_ = nullptr;
    };
}