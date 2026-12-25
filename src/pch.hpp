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

template<typename T>
using ComPtr = Microsoft::WRL::ComPtr<T>;