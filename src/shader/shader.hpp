#pragma once

#include <pch.hpp>

namespace Blackstone {
    class Shader final {
    public:
        Shader(ComPtr<ID3D11VertexShader> vertex_shader, ComPtr<ID3D11PixelShader> pixel_shader);
        ~Shader();

        static Shader from_file(const std::string& vertex_filepath, const std::string& pixel_filepath);

        ComPtr<ID3D11VertexShader> vertex() const noexcept;
        ComPtr<ID3D11PixelShader> pixel() const noexcept;

    private:
        ComPtr<ID3D11VertexShader> vertex_shader_;
        ComPtr<ID3D11PixelShader> pixel_shader_;
    };
}