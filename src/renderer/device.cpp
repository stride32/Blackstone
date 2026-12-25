#include "device.hpp"

#include <event/event_bus.hpp>
#include <events/app_quit_event.hpp>

namespace Blackstone {
    Device::Device() {
        if (!create_device()) {
            #ifdef DEBUG_
                std::cerr << "[DEVICE]: Failed to create device" << std::endl;
            #endif

            EventBus::publish(ApplicationQuitEvent{1});
            
            return;
        }

        if (!initialize_dxgi()) {
            #ifdef DEBUG_
                std::cerr << "[DEVICE]: Failed to initialize DXGI factory." << std::endl;
            #endif

            EventBus::publish(ApplicationQuitEvent{1});
            
            return;
        }
    }

    Device::~Device() {}

    bool Device::create_device() {
        #ifdef DEBUG_
            constexpr UINT flags = D3D11_CREATE_DEVICE_DEBUG;
        #else
            constexpr UINT flags = 0;
        #endif

        constexpr D3D_FEATURE_LEVEL levels[] = {
            D3D_FEATURE_LEVEL_11_1,
            D3D_FEATURE_LEVEL_11_0
        };

        HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, levels, ARRAYSIZE(levels), D3D11_SDK_VERSION, device_.GetAddressOf(), &level_, device_context_.GetAddressOf());

        return SUCCEEDED(hr);
    }

    bool Device::initialize_dxgi() {
        return SUCCEEDED(CreateDXGIFactory1(IID_PPV_ARGS(dxgi_factory_.GetAddressOf())));
    }

    ComPtr<ID3D11Device> Device::device() const noexcept {
        return device_;
    }

    ComPtr<ID3D11DeviceContext> Device::context() const noexcept {
        return device_context_;
    }

    ComPtr<IDXGIFactory2> Device::dxgi_factory() const noexcept {
        return dxgi_factory_;
    }

}