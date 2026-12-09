// Standalone host test. Compile with main/apps/app_chain_snake/snake_game.cpp (C++17).
#include "../main/apps/app_chain_snake/snake_game.h"

#include <algorithm>
#include <array>
#include <cassert>

using chain_snake::SnakeGame;
using chain_snake::State;

namespace {
bool lit(const SnakeGame& game, int cell)
{
    return (game.frame(false)[cell / 8] & (0x80U >> (cell % 8))) != 0;
}

void checkTurnsAndPause()
{
    SnakeGame game;
    game.reset(42);
    assert(game.state() == State::Ready && game.frame(false)[3] == 0x70);
    game.press(42);
    game.steer(-110, 0);  // Reverse.
    game.steer(0, 15);    // Dead zone.
    game.step();
    assert(lit(game, 28));
    game.steer(6, 95);
    game.steer(0, 0);     // Release before the next tick.
    game.steer(0, -100);  // The first legal turn still wins.
    game.step();
    assert(lit(game, 20));
    game.pause();
    const auto frozen = game.frame(true);
    game.step();
    assert(game.state() == State::Paused && game.frame(true) == frozen);
    game.press(43);
    for (int i = 0; i < 3; ++i) game.step();
    assert(game.state() == State::Lost);
    game.press(44);
    assert(game.state() == State::Playing && game.score() == 0);
}

// Follow a cycle through all 64 cells. With 63 segments this exercises the
// last free food cell and, upon winning, the final insertion into the body array.
void checkFullBoard()
{
    std::array<int, 64> cycle{};
    int count = 0;
    for (int y = 7; y >= 0; --y) {
        for (int i = 1; i <= 7; ++i) cycle[count++] = y * 8 + (y % 2 ? i : 8 - i);
    }
    for (int y = 0; y < 8; ++y) cycle[count++] = y * 8;
    for (unsigned seed = 1; seed <= 16; ++seed) {
        SnakeGame game;
        game.reset(seed);
        game.press(seed);
        int index = static_cast<int>(std::find(cycle.begin(), cycle.end(), 27) - cycle.begin());
        for (int steps = 0; game.state() == State::Playing && steps < 4096; ++steps) {
            const int from = cycle[index];
            index          = (index + 1) % 64;
            const int to   = cycle[index];
            game.steer((to % 8 - from % 8) * 100, (from / 8 - to / 8) * 100);
            game.step();
            assert(lit(game, to) && game.headCell() == to);
            if (game.state() == State::Playing) {
                const int food = game.foodCell();
                assert(food >= 0 && food < 64 && !lit(game, food));
                assert(game.frame(true)[food / 8] & (0x80U >> (food % 8)));
            }
        }
        assert(game.state() == State::Won && game.score() == 61 && game.foodCell() == -1);
        for (auto row : game.frame(true)) assert(row == 0xFF);
    }
}

void checkTailAndBodyCollision()
{
    // Grow a straight snake, then curl into the departing tail (length 4)
    // or a segment that remains occupied (length 5).
    for (int target = 4; target <= 5; ++target) {
        bool checked = false;
        for (unsigned seed = 1; seed <= 100000 && !checked; ++seed) {
            SnakeGame game;
            game.reset(seed);
            game.press(seed);
            game.step();
            if (game.score() != 1) continue;
            if (target == 5) {
                game.step();
                if (game.score() != 2) continue;
            }
            game.steer(0, 100);
            game.step();
            game.steer(-100, 0);
            game.step();
            if (game.score() != target - 3) continue;
            game.steer(0, -100);
            game.step();
            assert(game.state() == (target == 4 ? State::Playing : State::Lost));
            checked = true;
        }
        assert(checked);
    }
}
}  // namespace

int main()
{
    checkTurnsAndPause();
    checkFullBoard();
    checkTailAndBodyCollision();
}
