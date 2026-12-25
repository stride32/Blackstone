#pragma once

#include <event/event.hpp>

namespace Blackstone {
    class ApplicationQuitEvent : public Event {
    public:
        ApplicationQuitEvent(int error_code) : code(error_code) {};
        ~ApplicationQuitEvent() override {}

        int code;
    };
}