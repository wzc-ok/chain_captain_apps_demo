/*
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include "../snake_game.h"

namespace chain_snake {

enum class Link { Scanning, NeedJoystick, Connected, Unavailable };

class SnakeView {
public:
    void update(const SnakeGame& game, Link link);

private:
    bool _drawn = false;
    std::array<std::uint8_t, 8> _rows{};
    int _head    = -1;
    int _food    = -1;
    State _state = State::Ready;
    Link _link   = Link::Scanning;
    int _score   = 0;
};

}  // namespace chain_snake
