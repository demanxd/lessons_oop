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

#include "EntityFactory.h"
#include "GameState.h"

enum GameState {
    STATE_MENU,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER
};

class Game {
public:
    Game();
    ~Game();

    void init();
    void act(float dt);
    void draw();
    void finalize();
    void reset();
    void state_act(float dt);
    void state_input();
    void state_draw();

    GameState get_state() const { return _state; }
    void set_state(GameState state);

    int get_life_count() const { return _life_count; }
    void set_life_count(int count) { _life_count = count; }

    void damage_life();
    bool is_game_over() const { return _life_count < 1; }

    static const int INITIAL_LIFE_COUNT = 3;
    static const int ASTEROID1_COUNT = 3;
    static const int ASTEROID2_COUNT = 6;
    static const int ASTEROID3_COUNT = 8;

    EntityFactory& get_factory() { return _factory; }

private:
    void _switch_state(GameState state);

    GameState _state;
    IGameState* _current_state;
    int _life_count;
    EntityFactory _factory;
};
