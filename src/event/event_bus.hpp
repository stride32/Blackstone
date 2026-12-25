#pragma once

#include <event/event.hpp>
#include <pch.hpp>
#include <unordered_map>

namespace Blackstone {
    class EventBus final {
    public:
        template<typename T>
        requires std::derived_from<T, Event>
        using EventHandler = std::function<void(const T&)>;

        template<typename T, typename F>
        requires std::derived_from<T, Event>
        static void subscribe(F&& handler) {
            auto wrapper = [fn = std::forward<F>(handler)](const Event& event) {
                fn(static_cast<const T&>(event));
            };

            handlers_[typeid(T)].push_back(std::move(wrapper));
        }

        template<typename T>
        requires std::derived_from<T, Event>
        static void publish(const T& event) {
            auto it = handlers_.find(typeid(T));

            if (it == handlers_.end()) {
                return;
            }

            for (auto& handler : it->second) {
                handler(event);
            }
        }

    private:
        using Listener = std::function<void(const Event&)>;

        inline static std::unordered_map<std::type_index, std::vector<Listener>> handlers_;
    };
}