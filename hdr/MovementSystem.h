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
#include "Constants.h"
#include "Engine.h"
#include <vector>
#include <algorithm>
#include <cmath>


class EntityManager;

class MovementSystem {
public:
    void add_entity(Entity e) { _entities.push_back(e.id()); _mgr = e.manager(); }
    void remove_entity(uint32_t id) {
        _entities.erase(std::remove(_entities.begin(), _entities.end(), id), _entities.end());
    }

    std::vector<uint32_t>& get_entities() { return _entities; }

    void act(float dt) {
        for (auto id : _entities) {
            auto* pos = _mgr->get_component_ptr<Position>(id);
            auto* vel = _mgr->get_component_ptr<Velocity>(id);
            if (!pos || !vel) continue;

            pos->x += vel->dx * dt;
            pos->y += vel->dy * dt;

            if (pos->x < Constants::border_width || pos->x > SCREEN_WIDTH - Constants::border_width) {
                vel->dx = -vel->dx;
            }
            if (pos->y < Constants::border_width || pos->y > SCREEN_HEIGHT - Constants::border_width) {
                vel->dy = -vel->dy;
            }
        }
    }

private:
    std::vector<uint32_t> _entities;
    EntityManager* _mgr = nullptr;
};
