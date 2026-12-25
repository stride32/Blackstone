#pragma once

#include <pch.hpp>

namespace Blackstone {
    class ShaderCompiler final {
    public:
        ShaderCompiler();
        ~ShaderCompiler();

        static bool compile(const std::wstring& filepath, const std::string& entry, const std::string& profile, ComPtr<ID3DBlob>& blob);
    };
}