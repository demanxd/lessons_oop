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

#include "GameState.h"
#include "Game.h"
#include "Engine.h"
#include "MovementSystem.h"
#include "CollisionSystem.h"
#include "InputSystem.h"
#include "RenderingSystem.h"
#include "DeathCleanupSystem.h"
#include "EventTypes.h"
#include "Constants.h"
#include "EntityManager.h"
#include <cstdlib>
#include <ctime>
#include "Logger.h"


class PlayingState : public IGameState {
public:
    PlayingState(Game* game) : _game(game), _initialized(false) {}

    void on_act(float dt) override {
        Logger::instance().log(LogLevel::DEBUG, "PLAYING", "on_act: dt=%.3f, initialized=%d\n", dt, (int)_initialized);
        if (!_initialized) {
            init_systems();
            _initialized = true;
        }

        if (_game->get_life_count() < 1) {
            Logger::instance().log(LogLevel::WARNING, "PLAYING", "on_act: game over, switching to GAME_OVER\n");
            _game->set_state(STATE_GAME_OVER);
            return;
        }

        _input.act(dt);
        _movement.act(dt);
        _collisions.act(dt);
        _cleanup.act(dt);

        process_splits();
    }

    void on_draw() override {
        Logger::instance().log(LogLevel::DEBUG, "PLAYING", "on_draw: rendering %zu entities\n", _rendering.get_entities().size());
        _rendering.draw();
    }

    void on_input() override {
        if (is_key_just_pressed(VK_ESCAPE)) {
            _game->set_state(STATE_PAUSED);
        }

        if (is_key_just_pressed(VK_SPACE)) {
            fire_projectile();
        }

        for (auto id : _input.get_entities()) {
            _mgr->set_entity_flag(id, EntityFlag::Active);
        }
    }

    void on_enter() override {
        _initialized = false;
    }

    void on_exit() override {
        _initialized = false;
    }

    ~PlayingState() { delete _mgr; }

private:
    void init_systems() {
        Logger::instance().log(LogLevel::INFO, "PLAYING", "init_systems: creating EntityManager\n");
        _mgr = new EntityManager();

        // Create object pools
        for (int i = 0; i < 64; i++) {
            _projectile_pool.acquire();
        }
        for (int i = 0; i < 128; i++) {
            _asteroid_pool.acquire();
        }

        // Configure factory with pools
        Logger::instance().log(LogLevel::INFO, "PLAYING", "init_systems: setting pool pointers\n");
        _game->get_factory().set_projectile_pool(&_projectile_pool);
        _game->get_factory().set_asteroid_pool(&_asteroid_pool);

        _events.subscribe<CollisionEvent>([this](const CollisionEvent& e) {
            handle_collision(e);
        });

        _events.subscribe<DeathEvent>([this](const DeathEvent& e) {
            handle_death(e);
        });

        _collisions.set_dispatcher(&_events);

        Logger::instance().log(LogLevel::INFO, "PLAYING", "init_systems: calling finalize()\n");
        _game->finalize();
        Logger::instance().log(LogLevel::INFO, "PLAYING", "init_systems: spawning asteroids\n");
        spawn_asteroids();
    }

    void spawn_asteroids() {
        Logger::instance().log(LogLevel::INFO, "PLAYING", "spawn_asteroids: spawning %d type1, %d type2, %d type3\n", Game::ASTEROID1_COUNT, Game::ASTEROID2_COUNT, Game::ASTEROID3_COUNT);
        for (int i = 0; i < Game::ASTEROID1_COUNT; i++) {
            auto a = _game->get_factory().create_asteroid(*_mgr, 1,
                (float)(Constants::border_width + rand() % (SCREEN_HEIGHT - 2 * Constants::border_width)),
                (float)(Constants::border_width + rand() % (SCREEN_WIDTH - 2 * Constants::border_width)));
            Logger::instance().log(LogLevel::DEBUG, "PLAYING", "spawn_asteroids: created asteroid id=%u, adding to systems\n", a.id());
            _add_entity(a);
        }
        for (int i = 0; i < Game::ASTEROID2_COUNT; i++) {
            auto a = _game->get_factory().create_asteroid(*_mgr, 2,
                (float)(Constants::border_width + rand() % (SCREEN_HEIGHT - 2 * Constants::border_width)),
                (float)(Constants::border_width + rand() % (SCREEN_WIDTH - 2 * Constants::border_width)));
            Logger::instance().log(LogLevel::DEBUG, "PLAYING", "spawn_asteroids: created asteroid id=%u, adding to systems\n", a.id());
            _add_entity(a);
        }
        for (int i = 0; i < Game::ASTEROID3_COUNT; i++) {
            auto a = _game->get_factory().create_asteroid(*_mgr, 3,
                (float)(Constants::border_width + rand() % (SCREEN_HEIGHT - 2 * Constants::border_width)),
                (float)(Constants::border_width + rand() % (SCREEN_WIDTH - 2 * Constants::border_width)));
            Logger::instance().log(LogLevel::DEBUG, "PLAYING", "spawn_asteroids: created asteroid id=%u, adding to systems\n", a.id());
            _add_entity(a);
        }
        Logger::instance().log(LogLevel::INFO, "PLAYING", "spawn_asteroids: done, total entities in rendering system: %zu\n", _rendering.get_entities().size());

        // Create ship
        auto ship = _game->get_factory().create_ship(*_mgr);
        _add_entity(ship);
    }

    void _add_entity(Entity e) {
        _movement.add_entity(e);
        _collisions.add_entity(e);
        _rendering.add_entity(e);
        _cleanup.add_entity(e);

        if (e.has_component<InputComponent>()) {
            _input.add_entity(e);
        }
    }

    void fire_projectile() {
        auto& entities = _movement.get_entities();
        if (entities.empty()) return;

        uint32_t ship_id = entities[0];
        auto* pos = _mgr->get_component_ptr<Position>(ship_id);
        auto* dir = _mgr->get_component_ptr<Point2DF>(ship_id);
        if (!pos || !dir) return;

        auto proj = _game->get_factory().create_projectile(*_mgr, pos->x, pos->y, Point2DF(-dir->x, -dir->y));
        _add_entity(proj);
    }

    void handle_collision(const CollisionEvent& e) {
        auto* asteroidA = e.a.get_component_ptr<AsteroidData>();
        auto* asteroidB = e.b.get_component_ptr<AsteroidData>();
        int healthA_current = 0, healthB_current = 0;
        if (auto* hA = _mgr->get_component_ptr<Health>(e.a.id())) healthA_current = hA->current;
        if (auto* hB = _mgr->get_component_ptr<Health>(e.b.id())) healthB_current = hB->current;

        if (asteroidA && healthB_current > 0) {
            auto* hB = const_cast<Health*>(_mgr->get_component_ptr<Health>(e.b.id()));
            hB->current--;
        }
        if (asteroidB && healthA_current > 0) {
            auto* hA = const_cast<Health*>(_mgr->get_component_ptr<Health>(e.a.id()));
            hA->current--;
        }
    }

    void handle_death(const DeathEvent& e) {
        auto* health = _mgr->get_component_ptr<Health>(e.who.id());
        if (health && health->current < 1) {
            _game->damage_life();
        }

        // Return ProjectileData to pool only if it came from the pool
        auto* pd = const_cast<ProjectileData*>(_mgr->get_component_ptr<ProjectileData>(e.who.id()));
        if (pd && pd->pool_obj) {
            pd->reset();
            _projectile_pool.release(pd->pool_obj);
        }

        // Return AsteroidData to pool only if it came from the pool
        auto* ad = const_cast<AsteroidData*>(_mgr->get_component_ptr<AsteroidData>(e.who.id()));
        if (ad && ad->pool_obj) {
            ad->reset();
            _asteroid_pool.release(ad->pool_obj);
        }
    }

    void process_splits() {
        auto& splits = _collisions.get_splits();
        for (auto& req : splits) {
            auto* pos = _mgr->get_component_ptr<Position>(req.entity_id);
            auto* size = _mgr->get_component_ptr<Point2DF>(req.entity_id);
            if (!pos || !size) continue;

            for (int i = 0; i < 4; i++) {
                auto new_asteroid = _game->get_factory().create_asteroid(
                    *_mgr, req.type - 1,
                    pos->x + (rand() % (int)size->x),
                    pos->y + (rand() % (int)size->y));
                _add_entity(new_asteroid);
            }
        }
        splits.clear();
    }

    Game* _game;
    EntityManager* _mgr = nullptr;
    MovementSystem _movement;
    CollisionSystem _collisions;
    InputSystem _input;
    RenderingSystem _rendering;
    DeathCleanupSystem _cleanup;
    EventDispatcher _events;
    ObjectPool<ProjectileData> _projectile_pool;
    ObjectPool<AsteroidData> _asteroid_pool;
    bool _initialized;
};

