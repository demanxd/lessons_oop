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

#include "Entity.h"
#include "Component.h"
#include "Engine.h"
#include <vector>
#include <algorithm>


class EntityManager;

class InputSystem {
public:
    void add_entity(Entity e) { _entities.push_back(e.id()); _mgr = e.manager(); }
    std::vector<uint32_t>& get_entities() { return _entities; }

    void act(float dt) {
        for (auto id : _entities) {
            auto* input = _mgr->get_component_ptr<InputComponent>(id);
            auto* vel = _mgr->get_component_ptr<Velocity>(id);
            auto* dir = _mgr->get_component_ptr<Point2DF>(id);
            if (!input || !vel || !dir) continue;

            float speed = input->speed;

            if (is_key_pressed(VK_LEFT)) {
                vel->dx = -speed;
                if (dir) dir->x = -1;
            } else if (is_key_pressed(VK_RIGHT)) {
                vel->dx = speed;
                if (dir) dir->x = 1;
            } else {
                vel->dx = 0;
            }

            if (is_key_pressed(VK_UP)) {
                vel->dy = -speed;
                if (dir) dir->y = -1;
            } else if (is_key_pressed(VK_DOWN)) {
                vel->dy = speed;
                if (dir) dir->y = 1;
            } else {
                vel->dy = 0;
            }
        }
    }

private:
    std::vector<uint32_t> _entities;
    EntityManager* _mgr = nullptr;
};
