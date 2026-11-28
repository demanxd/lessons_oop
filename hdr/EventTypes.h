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

#include "Event.h"
#include "Entity.h"
#include "Vec2.h"

enum class CollideDirection : int {
    COLLIDE_UP = 0,
    COLLIDE_RIGHT = 1,
    COLLIDE_DOWN = 2,
    COLLIDE_LEFT = 3,
    COLLIDE_UP_RIGHT = 4,
    COLLIDE_UP_LEFT = 5,
    COLLIDE_DOWN_RIGHT = 6,
    COLLIDE_DOWN_LEFT = 7
};

struct CollisionEvent : Event {
    Entity a;
    Entity b;
    CollideDirection direction;
    int32_t shape_id;
    CollisionEvent(Entity a_, Entity b_, CollideDirection dir_, int32_t id_)
        : a(a_), b(b_), direction(dir_), shape_id(id_) {}
};

struct DeathEvent : Event {
    Entity who;
    DeathEvent(Entity who_) : who(who_) {}
};

struct SpawnEvent : Event {
    Entity who;
    SpawnEvent(Entity who_) : who(who_) {}
};

struct GameStateChangedEvent : Event {
    int old_state;
    int new_state;
};
