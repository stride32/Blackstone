#pragma once

#include <pch.hpp>

#include <renderer/device.hpp>

namespace Blackstone {
    class Capture {
    public:
        Capture(Device* device);
        ~Capture();

        void start(HWND target);
        void stop();

        ID3D11Texture2D get_latest_frame() const noexcept;
     
    private:
        bool create_winrt_device();
        bool create_item(HWND target);
        bool create_frame_pool();

        void on_frame(wgc::Direct3D11CaptureFramePool const& sender, winrt::Windows::Foundation::IInspectable const& args);

        winrt::com_ptr<ID3D11Texture2D> latest_frame_;

        Device* device_;

        wgd11::IDirect3DDevice winrt_device_;
        wgc::GraphicsCaptureItem item_;
        wgc::GraphicsCaptureSession session_;
        wgc::Direct3D11CaptureFramePool frame_pool_;
        winrt::event_token frame_token_;
        wg::SizeInt32 last_size_;
    };
}