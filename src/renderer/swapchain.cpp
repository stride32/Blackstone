#include "swapchain.hpp"

#include <event/event_bus.hpp>
#include <events/app_quit_event.hpp>
#include <events/window_resize_event.hpp>

namespace Blackstone {
    Swapchain::Swapchain(Device* device, uint64_t width, uint64_t height, HWND hwnd) : device_(device), width_(width), height_(height), hwnd_(hwnd) {

        if (!create_swapchain()) {
            #ifdef DEBUG_
                std::cerr << "[SWAPCHAIN]: Failed to create swapchain." << std::endl;
            #endif

            EventBus::publish(ApplicationQuitEvent{1});
            
            return;
        }

        if (!create_resources()) {
            #ifdef DEBUG_
                std::cerr << "[SWAPCHAIN]: Failed to create swapchain resources." << std::endl;
            #endif

            EventBus::publish(ApplicationQuitEvent{1});
            
            return;
        }

        EventBus::subscribe<WindowResizeEvent>([this](const WindowResizeEvent& event) {
            width_ = event.width;
            height_ = event.height;

            if (!resize()) {
                #ifdef DEBUG_
                    std::cerr << "[SWAPCHAIN]: Failed to resize swapchain." << std::endl;
                #endif

                return;
            }
        });
    }

    Swapchain::~Swapchain() = default;

    bool Swapchain::create_swapchain() {
        DXGI_SWAP_CHAIN_DESC1 desc = {};
        desc.Width = width_;
        desc.Height = height_;
        desc.Format = DXGI_FORMAT::DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.SampleDesc.Quality = 0;
        desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        desc.BufferCount = 2;
        desc.SwapEffect = DXGI_SWAP_EFFECT::DXGI_SWAP_EFFECT_DISCARD;
        desc.Scaling = DXGI_SCALING::DXGI_SCALING_STRETCH;
        desc.Flags = {};

        DXGI_SWAP_CHAIN_FULLSCREEN_DESC fullscreen_desc = {};
        fullscreen_desc.Windowed = true;

        ComPtr<ID3D11Device> device = device_->device();
        ComPtr<IDXGIFactory2> factory = device_->dxgi_factory();

        return SUCCEEDED(factory->CreateSwapChainForHwnd(
            device.Get(),
            hwnd_,
            &desc,
            &fullscreen_desc,
            nullptr,
            &swapchain_
        ));
    }

    bool Swapchain::create_resources() {
        if (FAILED(swapchain_->GetBuffer(0, IID_PPV_ARGS(&back_buffer_)))) {
            return false;
        }

        ComPtr<ID3D11Device> device = device_->device();

        if (FAILED(device->CreateRenderTargetView(back_buffer_.Get(), nullptr, &render_target_))) {
            return false;
        }

        return true;
    }

    void Swapchain::destroy_resources() {
        back_buffer_.Reset();
        render_target_.Reset();
    }

    bool Swapchain::resize() {
        device_->context()->Flush();

        destroy_resources();

        if (FAILED(swapchain_->ResizeBuffers(0, width_, height_, DXGI_FORMAT::DXGI_FORMAT_B8G8R8A8_UNORM, 0))) {
            return false;
        }

        return create_resources();
    }

    ComPtr<IDXGISwapChain1> Swapchain::swapchain() const noexcept {
        return swapchain_;
    }
}