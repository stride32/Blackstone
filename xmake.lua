add_rules("mode.debug", "mode.release")

target("Blackstone")
    set_kind("binary")
    set_policy("build.ccache", true)
    set_languages("cxx23")
    set_pcxxheader("src/pch.hpp")
    add_files("src/**.cpp")
    add_includedirs("src/")
    add_syslinks("d3d11", "dxgi", "d3dcompiler", "dxguid", "user32", "gdi32", "runtimeobject", "ole32", "oleaut32")

    if is_plat("windows") then
        if is_mode("debug") then
            add_ldflags("/SUBSYSTEM:CONSOLE", {force = true})
        else
            add_ldflags("/SUBSYSTEM:WINDOWS", {force = true})
        end
    end
    
    if is_mode("debug") then
        add_defines("DEBUG_")
        set_symbols("debug")
        set_optimize("none")
    elseif is_mode("release") then
        add_defines("NDEBUG")
        set_symbols("hidden")
        set_optimize("fastest")
    end

    --if not is_plat("windows") then
    --    raise("[ERROR]: Blackstone only supports Windows 10 and 11")
    --end 