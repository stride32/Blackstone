#pragma once

#include <pch.hpp>

namespace Blackstone {
    class Device final {
    public:
        Device();
        ~Device();

        ComPtr<ID3D11Device> device() const noexcept;
        ComPtr<ID3D11DeviceContext> context() const noexcept;
        ComPtr<IDXGIFactory2> dxgi_factory() const noexcept;

    private:
        bool create_device();
        bool initialize_dxgi();

        D3D_FEATURE_LEVEL level_;

        ComPtr<ID3D11Device> device_ = nullptr;
        ComPtr<ID3D11DeviceContext> device_context_ = nullptr;
        ComPtr<IDXGIFactory2> dxgi_factory_ = nullptr;
    };
}