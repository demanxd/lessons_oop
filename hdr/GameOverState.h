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

class GameOverState : public IGameState {
public:
    GameOverState(Game* game) : _game(game) {}

    void on_act(float dt) override {}

    void on_draw() override {
        int cx = SCREEN_WIDTH / 2;
        int cy = SCREEN_HEIGHT / 2;

        draw_text(cx - 100, cy - 40, "GAME OVER", 0xFF0000);
        draw_text(cx - 75, cy + 20, "Press SPACE", 0xAAAAAA);
    }

    void on_input() override {
        if (is_key_just_pressed(VK_SPACE)) {
            _game->init();
            _game->set_state(STATE_PLAYING);
        }
    }

    void on_enter() override {}
    void on_exit() override {}

private:
    void draw_text(int x, int y, const char* text, uint32_t color) {
        int len = 0;
        while (text[len]) len++;
        int start_x = x - (len * 4);
        for (int i = 0; i < len; i++) {
            buffer[start_x + i * 8][y] = color;
            buffer[start_x + i * 8][y + 1] = color;
            buffer[start_x + i * 8][y + 2] = color;
            buffer[start_x + i * 8][y + 3] = color;
        }
    }

    Game* _game;
};
