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
#include "Event.h"
#include "EventTypes.h"
#include "Constants.h"
#include "Engine.h"
#include <vector>
#include <algorithm>
#include <cmath>


class EntityManager;


class CollisionSystem {
public:
    struct SplitRequest {
        uint32_t entity_id;
        int type;
    };

    void add_entity(Entity e) { _entities.push_back(e.id()); _mgr = e.manager(); }
    void set_dispatcher(EventDispatcher* d) { _dispatcher = d; }

    std::vector<uint32_t>& get_entities() { return _entities; }
    std::vector<SplitRequest>& get_splits() { return _should_split; }

    void act(float dt) {
        std::vector<uint32_t> to_remove;

        for (size_t i = 0; i < _entities.size(); i++) {
            for (size_t j = i + 1; j < _entities.size(); j++) {
                uint32_t a_id = _entities[i];
                uint32_t b_id = _entities[j];

                if (_mgr->get_entity_flag(a_id, EntityFlag::Dead) || _mgr->get_entity_flag(b_id, EntityFlag::Dead)) continue;

                auto* colA = _mgr->get_component_ptr<Collider>(a_id);
                auto* colB = _mgr->get_component_ptr<Collider>(b_id);
                if (!colA || !colB) continue;

                if ((colA->layer & colB->mask) == 0) continue;
                if ((colB->layer & colA->mask) == 0) continue;

                auto* posA = _mgr->get_component_ptr<Position>(a_id);
                auto* posB = _mgr->get_component_ptr<Position>(b_id);
                auto* sizeA = _mgr->get_component_ptr<Size>(a_id);
                auto* sizeB = _mgr->get_component_ptr<Size>(b_id);
                if (!posA || !posB || !sizeA || !sizeB) continue;

                if (check_collision(*posA, *sizeA, *posB, *sizeB)) {
                    CollideDirection dir = get_collision_direction(*posA, *sizeA, *posB, *sizeB);

                    Entity a(a_id, _mgr);
                    Entity b(b_id, _mgr);
                    CollisionEvent event{a, b, dir, -1};
                    _dispatcher->publish(event);

                    auto* asteroidA = _mgr->get_component_ptr<AsteroidData>(a_id);
                    auto* asteroidB = _mgr->get_component_ptr<AsteroidData>(b_id);
                    auto* projectileA = _mgr->get_component_ptr<ProjectileData>(a_id);
                    auto* projectileB = _mgr->get_component_ptr<ProjectileData>(b_id);

                    if (asteroidA && (colA->layer & colB->mask) != 0) {
                        _mgr->set_entity_flag(a_id, EntityFlag::Dead);
                        to_remove.push_back(a_id);
                        if (asteroidA->split_count > 0) {
                            _should_split.push_back({a_id, asteroidA->type});
                        }
                    }
                    if (projectileA && projectileA->active) {
                        _mgr->set_entity_flag(a_id, EntityFlag::Dead);
                        to_remove.push_back(a_id);
                    }
                    if (asteroidB && (colB->layer & colA->mask) != 0) {
                        _mgr->set_entity_flag(b_id, EntityFlag::Dead);
                        to_remove.push_back(b_id);
                        if (asteroidB->split_count > 0) {
                            _should_split.push_back({b_id, asteroidB->type});
                        }
                    }
                    if (projectileB && (colB->layer & colA->mask) != 0 && projectileB->active) {
                        _mgr->set_entity_flag(b_id, EntityFlag::Dead);
                        to_remove.push_back(b_id);
                    }
                }
            }
        }

        for (auto id : to_remove) {
            Entity e(id, _mgr);
            DeathEvent de{e};
            _dispatcher->publish(de);
            _entities.erase(std::remove(_entities.begin(), _entities.end(), id), _entities.end());
        }
    }

private:
    bool check_collision(const Position& p1, const Size& s1, const Position& p2, const Size& s2) {
        return (p1.x < p2.x + s2.x && p1.x + s1.x > p2.x &&
                p1.y < p2.y + s2.y && p1.y + s1.y > p2.y);
    }

    CollideDirection get_collision_direction(const Position& p1, const Size& s1, const Position& p2, const Size& s2) {
        float overlapX = std::min(p1.x + s1.x, p2.x + s2.x) - std::max(p1.x, p2.x);
        float overlapY = std::min(p1.y + s1.y, p2.y + s2.y) - std::max(p1.y, p2.y);

        if (overlapX < overlapY) {
            return (p1.x < p2.x) ? CollideDirection::COLLIDE_RIGHT : CollideDirection::COLLIDE_LEFT;
        }
        return (p1.y < p2.y) ? CollideDirection::COLLIDE_DOWN : CollideDirection::COLLIDE_UP;
    }

    std::vector<uint32_t> _entities;
    std::vector<SplitRequest> _should_split;
    EntityManager* _mgr = nullptr;
    EventDispatcher* _dispatcher = nullptr;
};
