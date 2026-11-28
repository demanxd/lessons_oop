/* MIT License
 * 
 * Copyright (c) 2026 Voronezh State University
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
*/

#pragma once

#include <functional>
#include <unordered_map>
#include <typeindex>
#include <vector>
#include <memory>

class Event {
public:
    virtual ~Event() = default;
};

template<typename T>
class TypedEvent : public Event {
public:
    T data;
    TypedEvent() = default;
    TypedEvent(const T& d) : data(d) {}
    TypedEvent(T&& d) : data(std::move(d)) {}
};

class EventDispatcher {
public:
    template<typename T>
    void subscribe(std::function<void(const T&)> handler) {
        using EventType = T;
        auto wrapper = [handler](const Event& e) {
            handler(static_cast<const EventType&> (e));
        };
        _subscribers[std::type_index(typeid(T))].push_back(wrapper);
    }

    template<typename T>
    void publish(const T& event) {
        auto it = _subscribers.find(std::type_index(typeid(T)));
        if (it != _subscribers.end()) {
            for (auto& handler : it->second) {
                handler(event);
            }
        }
    }

    template<typename T>
    void unsubscribe_all() {
        _subscribers.erase(std::type_index(typeid(T)));
    }

    void clear_all() { _subscribers.clear(); }

private:
    std::unordered_map<std::type_index, std::vector<std::function<void(const Event&)>>> _subscribers;
};