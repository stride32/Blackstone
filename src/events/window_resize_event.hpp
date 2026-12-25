#pragma once

#include <event/event.hpp>

namespace Blackstone {
    class WindowResizeEvent : public Event {
    public:
        WindowResizeEvent(uint64_t width_, uint64_t height_) : width(width_), height(height_) {};
        ~WindowResizeEvent() override {}

        uint64_t width;
        uint64_t height;
    };
}