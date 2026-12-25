#pragma once

#include <string>
#include <windows.h>
#include <functional>
#include <unordered_map>
#include <typeindex>
#include <vector>
#include <memory>
#include <iostream>
#include <utility>
#include <d3d11.h>
#include <dxgi1_3.h>
#include <wrl.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <windows.graphics.capture.interop.h>
#include <windows.graphics.directx.direct3d11.interop.h>

namespace wf = winrt::Windows::Foundation;
namespace wg = winrt::Windows::Graphics;
namespace wgc = winrt::Windows::Graphics::Capture;
namespace wgd = winrt::Windows::Graphics::DirectX;
namespace wgd11 = winrt::Windows::Graphics::DirectX::Direct3D11;

template<typename T>
using ComPtr = Microsoft::WRL::ComPtr<T>;