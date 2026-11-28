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

#define _DEFAULT_SOURCE

#include "Engine.h"
#include "Game.h"
#include "Constants.h"
#include "MenuState.h"
#include "PlayingState.h"
#include "PausedState.h"
#include "GameOverState.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include "Logger.h"


Game::Game()
    : _state(STATE_MENU)
    , _current_state(nullptr)
    , _life_count(INITIAL_LIFE_COUNT)
    , _factory()
{
    Logger::instance().log(LogLevel::INFO, "GAME", "constructor: state=%d\n", (int)_state);
    _current_state = new MenuState(this);
    _current_state->on_enter();
}

Game::~Game() {
    finalize();
    delete _current_state;
}

void Game::init() {
    srand(time(0));
    Logger::instance().log(LogLevel::INFO, "GAME", "init: calling reset()\n");
    reset();
    Logger::instance().log(LogLevel::INFO, "GAME", "init: switching to PLAYING\n");
    _switch_state(STATE_PLAYING);
}

void Game::reset() {
    Logger::instance().log(LogLevel::INFO, "GAME", "reset: deleting current state (was %d), creating MenuState\n", (int)_state);
    _state = STATE_MENU;
    delete _current_state;
    _current_state = new MenuState(this);
    _current_state->on_enter();
}

void Game::damage_life() {
    Logger::instance().log(LogLevel::WARNING, "GAME", "damage_life: life_count=%d\n", _life_count - 1);
    _life_count--;
}

void Game::act(float dt) {
}

void Game::draw() {
}

void Game::set_state(GameState state) {
    Logger::instance().log(LogLevel::INFO, "GAME", "set_state: %d -> %d\n", (int)_state, (int)state);
    if (state != _state) {
        _switch_state(state);
    }
}

void Game::finalize() {
    Logger::instance().log(LogLevel::DEBUG, "GAME", "finalize: resetting life_count to %d\n", INITIAL_LIFE_COUNT);
    _life_count = INITIAL_LIFE_COUNT;
}

void Game::_switch_state(GameState state) {
    Logger::instance().log(LogLevel::INFO, "GAME", "_switch_state: deleting current (%p), creating new for state=%d\n", (void*)_current_state, (int)state);
    delete _current_state;
    _current_state = nullptr;
    _state = state;

    switch (state) {
    case STATE_MENU:
        Logger::instance().log(LogLevel::INFO, "GAME", "_switch_state: creating MenuState (%p)\n", (void*)(_current_state = new MenuState(this)));
        break;
    case STATE_PLAYING:
        Logger::instance().log(LogLevel::INFO, "GAME", "_switch_state: creating PlayingState (%p)\n", (void*)(_current_state = new PlayingState(this)));
        break;
    case STATE_PAUSED:
        _current_state = new PausedState(this);
        break;
    case STATE_GAME_OVER:
        _current_state = new GameOverState(this);
        break;
    }

    if (_current_state) {
        Logger::instance().log(LogLevel::DEBUG, "GAME", "_switch_state: calling on_enter(), state=%d\n", (int)_state);
        _current_state->on_enter();
    }
}

void Game::state_act(float dt) {
    Logger::instance().log(LogLevel::DEBUG, "GAME", "state_act: dt=%.3f, current_state=%p\n", dt, (void*)_current_state);
    if (_current_state) {
        _current_state->on_act(dt);
    }
}

void Game::state_input() {
    if (_current_state) {
        Logger::instance().log(LogLevel::DEBUG, "GAME", "state_input: calling on_input()\n");
        _current_state->on_input();
    }
}

void Game::state_draw() {
    if (_current_state) {
        Logger::instance().log(LogLevel::DEBUG, "GAME", "state_draw: calling on_draw()\n");
        _current_state->on_draw();
    }
}

