#pragma once

#include <pch.hpp>
#include "shader.hpp"

namespace Blackstone {
    struct PostProcessingShader {
        const std::string& name;
        const Shader& shader;
    };
}