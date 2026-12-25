#include "capture.hpp"

#include <event/event_bus.hpp>
#include <events/app_quit_event.hpp>
#include <events/window_resize_event.hpp>

namespace Blackstone {
    Capture::Capture(Device* device) : device_(device), frame_pool_(nullptr), session_(nullptr), item_(nullptr) {
        if (!create_winrt_device()) {
            #ifdef DEBUG_
                std::cerr << "[CAPTURE]: Failed to convert device to winrt device." << std::endl;
            #endif

            EventBus::publish(ApplicationQuitEvent{1});

            return;
        }
    }

    Capture::~Capture() {
        stop();
    };

    void Capture::start(HWND target) {
        if (!create_item(target)) {
            #ifdef DEBUG_
                std::cerr << "[CAPTURE]: Failed to create capture item." << std::endl;
            #endif

            EventBus::publish(ApplicationQuitEvent{1});

            return;
        }

        if (!create_frame_pool()) {
            #ifdef DEBUG_
                std::cerr << "[CAPTURE]: Failed to create frame pool." << std::endl;
            #endif

            EventBus::publish(ApplicationQuitEvent{1});

            return;
        }

        frame_token_ = frame_pool_.FrameArrived([this](wgc::Direct3D11CaptureFramePool const& sender, winrt::Windows::Foundation::IInspectable const& args) {
            on_frame(sender, args);
        });

        #ifdef DEBUG_
            std::cerr << "[CAPTURE]: Capture started" << std::endl;
        #endif
    }

    void Capture::stop() {
        if (frame_pool_) {
            frame_pool_.FrameArrived(frame_token_);
        }

        if (session_) {
            session_.Close();
        }

        if (frame_pool_) {
            frame_pool_.Close();
        }

        session_ = nullptr;
        frame_pool_ = nullptr;
        item_ = nullptr;

        #ifdef DEBUG_
            std::cerr << "[CAPTURE]: Capture stopped" << std::endl;
        #endif
    }

    bool Capture::create_winrt_device() {
        ID3D11Device* d3d_device = device_->device().Get();

        winrt::com_ptr<IDXGIDevice> dxgi_device;
        
        if (FAILED(d3d_device->QueryInterface(IID_PPV_ARGS(dxgi_device.put())))) {
            return false;
        }

        winrt::com_ptr<::IInspectable> inspectable;
        
        if (FAILED(CreateDirect3D11DeviceFromDXGIDevice(dxgi_device.get(), inspectable.put()))) {
            return false;
        }

        winrt_device_ = inspectable.as<winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice>();

        return true;
    }

    bool Capture::create_item(HWND target) {
        auto factory = winrt::get_activation_factory<wgc::GraphicsCaptureItem>();
        auto interop = factory.as<IGraphicsCaptureItemInterop>();

        return SUCCEEDED(interop->CreateForWindow(target, winrt::guid_of<wgc::GraphicsCaptureItem>(), winrt::put_abi(item_)));
    }

    bool Capture::create_frame_pool() {
        frame_pool_ = wgc::Direct3D11CaptureFramePool::CreateFreeThreaded(winrt_device_, wgd::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, item_.Size());
    
        last_size_ = item_.Size();

        // TODO: Maybe check if this succeded.

        session_ = frame_pool_.CreateCaptureSession(item_);

        return true;
    };

    void Capture::on_frame(wgc::Direct3D11CaptureFramePool const& sender, winrt::Windows::Foundation::IInspectable const& args) {
        wgc::Direct3D11CaptureFrame frame = sender.TryGetNextFrame();

        if (!frame) {
            return;
        }

        wg::SizeInt32 size = frame.ContentSize();

        if (size.Width != last_size_.Width || size.Height != last_size_.Height) {
            last_size_ = size;

            sender.Recreate(winrt_device_, wgd::DirectXPixelFormat::R8G8B8A8UIntNormalized, 2, size);

            return;
        }

        wgd11::IDirect3DSurface surface = frame.Surface();
    
        auto access = surface.as<Windows::Graphics::DirectX::Direct3D11::IDirect3DDxgiInterfaceAccess>();
    
        winrt::check_hresult(access->GetInterface(__uuidof(ID3D11Texture2D), latest_frame_.put_void()));
    }
}