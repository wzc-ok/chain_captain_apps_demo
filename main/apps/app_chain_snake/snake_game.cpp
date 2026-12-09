/*
 * SPDX-License-Identifier: MIT
 */
#include "snake_game.h"

#include <algorithm>
#include <cstdlib>

namespace chain_snake {

void SnakeGame::reset(std::uint32_t seed)
{
    _random.seed(seed);
    _body      = {27, 26, 25};
    _length    = InitialLength;
    _direction = _nextDirection = Direction::Right;
    _state                      = State::Ready;
    placeFood();
}

void SnakeGame::press(std::uint32_t seed)
{
    if (_state == State::Playing) {
        pause();
        return;
    }
    if (_state == State::Lost || _state == State::Won) reset(seed);
    _state = State::Playing;
}

void SnakeGame::pause()
{
    if (_state == State::Playing) _state = State::Paused;
    _nextDirection = _direction;
}

void SnakeGame::steer(int x, int y)
{
    constexpr int TurnThreshold = 48;
    if (_state != State::Playing || _nextDirection != _direction) return;
    if (std::max(std::abs(x), std::abs(y)) < TurnThreshold) return;

    const bool horizontal         = std::abs(x) >= std::abs(y);
    const bool movingHorizontally = _direction == Direction::Left || _direction == Direction::Right;
    if (horizontal == movingHorizontally) return;  // Only a perpendicular turn is legal.
    if (horizontal) {
        _nextDirection = x > 0 ? Direction::Right : Direction::Left;
    } else {
        _nextDirection = y > 0 ? Direction::Up : Direction::Down;
    }
}

void SnakeGame::step()
{
    if (_state != State::Playing) return;
    _direction = _nextDirection;
    int x      = _body.front() % 8;
    int y      = _body.front() / 8;
    switch (_direction) {
        case Direction::Left:
            --x;
            break;
        case Direction::Right:
            ++x;
            break;
        case Direction::Up:
            --y;
            break;
        case Direction::Down:
            ++y;
            break;
    }
    const int next     = y * 8 + x;
    const bool growing = next == _food;
    // On a normal move the tail vacates its cell before the head enters it.
    const auto occupiedEnd = _body.begin() + _length - (growing ? 0 : 1);
    if (x < 0 || x >= 8 || y < 0 || y >= 8 || std::find(_body.begin(), occupiedEnd, next) != occupiedEnd) {
        _state = State::Lost;
        return;
    }

    std::move_backward(_body.begin(), occupiedEnd, occupiedEnd + 1);
    _body.front() = static_cast<std::uint8_t>(next);
    if (growing) {
        ++_length;
        placeFood();
    }
}

void SnakeGame::placeFood()
{
    const int emptyCount = static_cast<int>(_body.size()) - _length;
    if (emptyCount == 0) {
        _food  = -1;
        _state = State::Won;
        return;
    }
    int skip            = std::uniform_int_distribution<int>(0, emptyCount - 1)(_random);
    const auto occupied = frame(false);
    for (int cell = 0; cell < 64; ++cell) {
        if (occupied[cell / 8] & (0x80U >> (cell % 8))) continue;
        if (skip-- == 0) {
            _food = cell;
            return;
        }
    }
}

std::uint32_t SnakeGame::stepIntervalMs() const
{
    return static_cast<std::uint32_t>(std::max(180, 350 - score() * 8));
}

std::array<std::uint8_t, 8> SnakeGame::frame(bool showFood) const
{
    std::array<std::uint8_t, 8> rows{};
    const auto light = [&](int cell) { rows[cell / 8] |= static_cast<std::uint8_t>(0x80U >> (cell % 8)); };
    for (int i = 0; i < _length; ++i) light(_body[i]);
    if (showFood && _food >= 0) light(_food);
    return rows;
}

}  // namespace chain_snake
