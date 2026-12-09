/*
 * SPDX-License-Identifier: MIT
 */
#include "view.h"

#include <M5GFX.h>
#include <assets/assets.h>
#include <cstdio>
#include <hal/hal.h>

namespace chain_snake {
namespace {

constexpr std::uint32_t Background = 0x142321;
constexpr std::uint32_t Ink        = 0xF0F5EB;
constexpr std::uint32_t BodyColor  = 0x65AE74;
constexpr std::uint32_t HeadColor  = 0xC8FFA6;
constexpr std::uint32_t FoodColor  = 0xFFAA54;
const lgfx::LVGLFont TitleFont{&font_noto_sans_semibold_20};
const lgfx::LVGLFont LabelFont{&font_noto_sans_semibold_16};
const lgfx::LVGLFont SmallFont{&font_noto_sans_semibold_14};

const char* statusText(Link link, State state)
{
    switch (link) {
        case Link::Unavailable:
            return "Chain unavailable";
        case Link::Scanning:
            return "Finding joystick...";
        case Link::NeedJoystick:
            return "Connect Chain Joystick";
        case Link::Connected:
            break;
    }
    switch (state) {
        case State::Ready:
            return "Ready";
        case State::Playing:
            return "Playing";
        case State::Paused:
            return "Paused";
        case State::Lost:
            return "Game over";
        case State::Won:
            return "Board complete!";
    }
    return "";
}

}  // namespace

void SnakeView::update(const SnakeGame& game, Link link)
{
    const auto state = game.state();
    const auto rows  = game.frame(false);
    if (_drawn && _rows == rows && _head == game.headCell() && _food == game.foodCell() && _state == state &&
        _link == link && _score == game.score())
        return;
    _drawn = true;
    _rows  = rows;
    _head  = game.headCell();
    _food  = game.foodCell();
    _state = state;
    _link  = link;
    _score = game.score();

    auto& canvas = GetHAL().gfxCanvas();
    canvas.fillScreen(Background);
    canvas.setTextDatum(lgfx::textdatum_t::top_left);
    canvas.setTextColor(Ink, Background);
    canvas.setFont(&TitleFont);
    canvas.drawString("Chain Snake", 10, 10);
    canvas.setTextDatum(lgfx::textdatum_t::top_right);
    canvas.setFont(&LabelFont);
    char score[16];
    std::snprintf(score, sizeof(score), "Score %d", _score);
    canvas.drawString(score, 230, 13);

    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            const int cell = y * 8 + x;
            auto color     = (rows[y] & (0x80U >> x)) ? BodyColor : 0x29403AU;
            if (cell == _head) color = HeadColor;
            if (cell == _food) color = FoodColor;
            canvas.fillRoundRect(57 + 16 * x, 37 + 16 * y, 14, 14, 3, color);
        }
    }

    canvas.setTextDatum(lgfx::textdatum_t::top_center);
    canvas.setFont(&LabelFont);
    canvas.drawString(statusText(link, state), 120, 171);
    canvas.setFont(&SmallFont);
    if (link == Link::Connected) {
        const char* action = "Stick / A to start";
        if (state == State::Playing) action = "Stick / A to pause";
        if (state == State::Paused) action = "Stick / A to resume";
        if (state == State::Lost || state == State::Won) action = "Stick / A to play again";
        canvas.drawString(action, 120, 196);
    }
    canvas.drawString("PWR to exit", 120, 217);
    GetHAL().presentGfx();
}

}  // namespace chain_snake
