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
#include "Vec2.h"
#include "Constants.h"
#include "EntityManager.h"
#include <cstdlib>
#include <ctime>
#include "Logger.h"


class EntityFactory {
public:
    void set_projectile_pool(ObjectPool<ProjectileData>* pool) { _projectile_pool = pool; }
    void set_asteroid_pool(ObjectPool<AsteroidData>* pool) { _asteroid_pool = pool; }

    Entity create_ship(EntityManager& mgr) {
        Logger::instance().log(LogLevel::INFO, "FACTORY", "create_ship\n");
        Entity e = mgr.create_entity();
        e.set_component<Position>(Position{SCREEN_HEIGHT / 2, SCREEN_WIDTH / 2});
        e.set_component<Velocity>(Velocity{0, 0});
        e.set_component<Point2DF>(Point2DF{1, 0});
        e.set_component<InputComponent>(InputComponent{true, Constants::speed_unit});
        e.set_component<Health>(Health{1});
        e.set_component<Sprite>(Sprite{Constants::color_ship});
        e.set_component<Collider>(Collider{0x01, 0x01});
        e.set_component<Size>(Size{10.0f, 10.0f});
        e.set_flag(EntityFlag::Static);
        return e;
    }

    Entity create_projectile(EntityManager& mgr, float x, float y, Point2DF dir) {
        Logger::instance().log(LogLevel::DEBUG, "FACTORY", "create_projectile: pos=(%.0f, %.0f), dir=(%.1f, %.1f)\n", x, y, dir.x, dir.y);
        Entity e = mgr.create_entity();
        e.set_component<Position>(Position{x, y});
        e.set_component<Velocity>(Velocity{0, 0});
        e.set_component<Point2DF>(Point2DF{dir.x, dir.y});

        if (_projectile_pool) {
            auto* pd = _projectile_pool->acquire();
            pd->active = true;
            ProjectileData copy(*pd);
            copy.pool_obj = pd;
            e.set_component<ProjectileData>(copy);
        } else {
            e.set_component<ProjectileData>(ProjectileData{true});
        }

        e.set_component<Health>(Health{1});
        e.set_component<Sprite>(Sprite{Constants::color_projectile});
        e.set_component<Collider>(Collider{0x02, 0x04});
        e.set_flag(EntityFlag::Active);
        return e;
    }

    Entity create_asteroid(EntityManager& mgr, int type, float x, float y) {
        Logger::instance().log(LogLevel::DEBUG, "FACTORY", "create_asteroid: type=%d, pos=(%.0f, %.0f), pool=%p\n", type, x, y, (void*)_asteroid_pool);
        Entity e = mgr.create_entity();
        e.set_component<Position>(Position{x, y});
        float speed = (type == 1) ? Constants::speed_unit : (Constants::speed_unit - 2);
        e.set_component<Velocity>(Velocity{speed, speed});

        int split_count = (type == 1) ? 4 : (type == 2) ? 8 : 16;

        if (_asteroid_pool) {
            auto* ad = _asteroid_pool->acquire();
            ad->type = type;
            ad->split_count = split_count;
            AsteroidData copy(*ad);
            copy.pool_obj = ad;
            e.set_component<AsteroidData>(copy);
        } else {
            e.set_component<AsteroidData>(AsteroidData{type, split_count});
        }

        float size = (type == 1) ? 40.0f : (type == 2) ? 25.0f : 15.0f;
        e.set_component<Health>(Health{static_cast<int>((type == 1) ? 4 : (type == 2) ? 8 : 16)});
        uint32_t color = (type == 1) ? Constants::color_asteroid1 : (type == 2) ? Constants::color_asteroid2 : Constants::color_asteroid3;
        e.set_component<Sprite>(Sprite{color});
        e.set_component<Collider>(Collider{0x03, (uint16_t)type});
        e.set_component<Size>(Size{size, size});
        e.set_flag(EntityFlag::Active);
        return e;
    }

private:
    ObjectPool<ProjectileData>* _projectile_pool = nullptr;
    ObjectPool<AsteroidData>* _asteroid_pool = nullptr;
};