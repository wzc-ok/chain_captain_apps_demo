/*
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <array>
#include <cstdint>
#include <random>

namespace chain_snake {

enum class State { Ready, Playing, Paused, Lost, Won };
enum class Direction { Left, Right, Up, Down };

class SnakeGame {
public:
    void reset(std::uint32_t seed);
    void press(std::uint32_t seed);
    void pause();
    void steer(int x, int y);
    void step();

    State state() const
    {
        return _state;
    }
    int score() const
    {
        return _length - InitialLength;
    }
    int headCell() const
    {
        return _body.front();
    }
    int foodCell() const
    {
        return _food;
    }  // -1 when the board is full.
    std::uint32_t stepIntervalMs() const;
    std::array<std::uint8_t, 8> frame(bool showFood) const;

private:
    static constexpr int InitialLength = 3;
    std::array<std::uint8_t, 64> _body{};  // Head first, each cell encoded as y * 8 + x.
    int _length              = InitialLength;
    int _food                = -1;
    Direction _direction     = Direction::Right;
    Direction _nextDirection = Direction::Right;
    State _state             = State::Ready;
    std::minstd_rand _random;

    void placeFood();
};

}  // namespace chain_snake
