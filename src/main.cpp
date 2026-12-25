#include <cstdlib>
#include <iostream>
#include <windows.h>
#include <application/application.hpp>

int run(HINSTANCE hInstance, int nCmdShow) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);

        Blackstone::Application* app = new Blackstone::Application(hInstance, nCmdShow);
        app->run();
        
        winrt::uninit_apartment();

        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        
        return EXIT_FAILURE;
    }
}

int main(int argc, char** argv)
{
    return run(GetModuleHandleW(nullptr), SW_SHOWDEFAULT);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    return run(hInstance, nCmdShow);
}
