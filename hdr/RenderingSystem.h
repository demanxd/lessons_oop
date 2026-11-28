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
#include <cstring>
#include <cmath>
#include "Logger.h"


class EntityManager;

class RenderingSystem {
public:
    void add_entity(Entity e) { _entities.push_back(e.id()); _mgr = e.manager(); }
    std::vector<uint32_t>& get_entities() { return _entities; }

    void draw() {
        Logger::instance().log(LogLevel::DEBUG, "RENDER", "draw: clearing buffer (%dx%d), %zu entities\n", SCREEN_HEIGHT, SCREEN_WIDTH, _entities.size());
        memset(buffer, 0, SCREEN_HEIGHT * SCREEN_WIDTH * sizeof(uint32_t));

        for (auto id : _entities) {
            auto* pos = _mgr->get_component_ptr<Position>(id);
            auto* sprite = _mgr->get_component_ptr<Sprite>(id);
            auto* size = _mgr->get_component_ptr<Size>(id);
            if (!pos || !sprite || !size) continue;

            Logger::instance().log(LogLevel::DEBUG, "RENDER", "draw: entity %u pos=(%.0f, %.0f), size=(%.1f, %.1f), color=0x%06X\n", id, pos->x, pos->y, size->x, size->y, sprite->color);
            Logger::instance().log(LogLevel::DEBUG, "RENDER", "draw: drawing circle at (%.0f, %.0f) radius (%.1f, %.1f)\n", pos->x, pos->y, size->x, size->y);
            draw_circle(pos->x, pos->y, size->x, size->y, sprite->color);
        }
    }

private:
    void draw_rect(float cx, float cy, float w, float h, uint32_t color) {
        int x0 = (int)(cx - w / 2);
        int y0 = (int)(cy - h / 2);
        int x1 = (int)(cx + w / 2);
        int y1 = (int)(cy + h / 2);

        for (int j = y0; j < y1 && j < SCREEN_HEIGHT; j++) {
            if (j < 0) continue;
            for (int i = x0; i < x1 && i < SCREEN_WIDTH; i++) {
                if (i < 0) continue;
                buffer[j][i] = color;
            }
        }
    }

    void draw_circle(float cx, float cy, float radius, float radiusY, uint32_t color) {
        int a = (int)(radius / 2);
        int b = (int)(radiusY / 2);
        for (int i = 0; i < a; i++) {
            for (int j = 0; j < (int)(std::sqrt(((a * a - i * i) * b * b) / (a * a))); j++) {
                if (i + (int)cx + a >= 0 && i + (int)cx + a < SCREEN_WIDTH &&
                    j + (int)cy + b >= 0 && j + (int)cy + b < SCREEN_HEIGHT) {
                    buffer[j + (int)cy + b][i + (int)cx + a] = color;
                }
            }
        }
        for (int i = 0; i < a; i++) {
            for (int j = -(int)(std::sqrt(((a * a - i * i) * b * b) / (a * a))); j < 0; j++) {
                if (i + (int)cx + a >= 0 && i + (int)cx + a < SCREEN_WIDTH &&
                    j + (int)cy + b >= 0 && j + (int)cy + b < SCREEN_HEIGHT) {
                    buffer[j + (int)cy + b][i + (int)cx + a] = color;
                }
            }
        }
        for (int i = 0; i > -a; i--) {
            for (int j = -(int)(std::sqrt(((a * a - i * i) * b * b) / (a * a))); j < 0; j++) {
                if (i + (int)cx + a >= 0 && i + (int)cx + a < SCREEN_WIDTH &&
                    j + (int)cy + b >= 0 && j + (int)cy + b < SCREEN_HEIGHT) {
                    buffer[j + (int)cy + b][i + (int)cx + a] = color;
                }
            }
        }
        for (int i = 0; i > -a; i--) {
            for (int j = 0; j < (int)(std::sqrt(((a * a - i * i) * b * b) / (a * a))); j++) {
                if (i + (int)cx + a >= 0 && i + (int)cx + a < SCREEN_WIDTH &&
                    j + (int)cy + b >= 0 && j + (int)cy + b < SCREEN_HEIGHT) {
                    buffer[j + (int)cy + b][i + (int)cx + a] = color;
                }
            }
        }
    }

    std::vector<uint32_t> _entities;
    EntityManager* _mgr = nullptr;
};
