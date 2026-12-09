/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */
#include "app_stackchan_remote.h"

#include <M5GFX.h>
#include <assets/assets.h>
#include <cstdio>
#include <hal/hal.h>

namespace {

constexpr std::uint32_t PollMs         = 50;
constexpr std::uint32_t MaxSampleAgeMs = 300;
constexpr std::uint32_t RepeatMs       = 250;
const lgfx::LVGLFont TitleFont{&font_noto_sans_semibold_20};
const lgfx::LVGLFont BodyFont{&font_noto_sans_semibold_16};
const lgfx::LVGLFont SmallFont{&font_noto_sans_semibold_14};

const ChainDeviceSnapshot* findJoystick(const ChainSnapshot& snapshot)
{
    for (const auto* side : {&snapshot.left, &snapshot.right}) {
        for (const auto& node : *side) {
            if (node.kind == ChainDeviceKind::Joystick) return &node;
        }
    }
    return nullptr;
}

}  // namespace

AppStackChanRemote::AppStackChanRemote()
{
    auto& info    = setAppInfo();
    info.name     = "StackChan Remote";
    info.icon     = const_cast<gfx_image_dsc_t*>(&image_app_stackchan_remote);
    info.userData = &_theme_color;
}

void AppStackChanRemote::onOpen()
{
    auto& hal = GetHAL();
    if (!hal.setDisplayRenderer(DisplayRenderer::Gfx)) {
        close();
        return;
    }
    _pose        = {};
    _joystick_id = 0;
    _sample_at   = 0;
    _polled_at   = hal.millis() - PollMs;
    _sent_at     = 0;
    _commanded   = false;
    _send_failed = false;
    _x = _y      = 0;
    _chain_ready = hal.beginChain();
    _radio_ready = _chain_ready && hal.beginEspNow(stackchan_remote::Channel);
    draw();
}

void AppStackChanRemote::onRunning()
{
    auto& hal = GetHAL();
    hal.updateButtonStates();
    if (hal.btnPwr.wasPressed()) {
        close();
        return;
    }

    const bool center = hal.btnA.wasPressed();
    const auto now    = hal.millis();
    if (!_radio_ready || (!center && now - _polled_at < PollMs)) return;
    _polled_at = now;

    const auto snapshot = hal.getChainSnapshot();
    const auto* node    = findJoystick(snapshot);
    const auto* stick   = node ? std::get_if<ChainJoystickData>(&node->data) : nullptr;
    // Sample the clock after obtaining the snapshot; the Chain worker is asynchronous.
    if (!stick || !stick->axesReadAt || hal.millis() - stick->axesReadAt > MaxSampleAgeMs) {
        if (_joystick_id) {
            _joystick_id = 0;
            _commanded   = false;
            _send_failed = false;
            _x = _y = 0;
            draw();
        }
        return;
    }

    const auto previous      = _pose.packet();
    const bool changed_stick = _joystick_id != node->id;
    bool redraw              = changed_stick || stick->x != _x || stick->y != _y;
    _x                       = stick->x;
    _y                       = stick->y;
    if (center) {
        _pose      = {};
        _commanded = true;
    } else if (!changed_stick && stick->axesReadAt != _sample_at) {
        const auto elapsed = stick->axesReadAt - _sample_at;
        if (elapsed <= MaxSampleAgeMs) _pose.advance(_x, _y, elapsed);
    }
    _joystick_id      = node->id;
    _sample_at        = stick->axesReadAt;
    const auto packet = _pose.packet();
    const bool moved  = packet != previous;
    _commanded |= moved;
    // Repeat the most recent absolute target to tolerate dropped broadcasts. No startup move.
    if (_commanded && (moved || center || now - _sent_at >= RepeatMs)) {
        const bool failed = !hal.sendEspNowBroadcast(packet.data(), packet.size());
        redraw |= moved || center || _send_failed != failed;
        _send_failed = failed;
        _sent_at     = now;
    }
    if (redraw) draw();
}

void AppStackChanRemote::draw()
{
    auto& canvas                       = GetHAL().gfxCanvas();
    constexpr std::uint32_t Background = 0x142229;
    constexpr std::uint32_t Text       = 0xEBF4F4;
    canvas.fillScreen(Background);
    canvas.setTextDatum(lgfx::textdatum_t::top_center);
    canvas.setTextColor(Text, Background);
    canvas.setFont(&TitleFont);
    canvas.drawString("StackChan Remote", 120, 9);
    canvas.setFont(&SmallFont);
#ifdef ESP_PLATFORM
    canvas.drawString("ESP-NOW   CH 1   ID 1", 120, 39);
#else
    canvas.drawString("Simulator   CH 1   ID 1", 120, 39);
#endif
    canvas.drawCircle(120, 115, 41, _theme_color);
    canvas.drawFastHLine(79, 115, 83, 0x45606A);
    canvas.drawFastVLine(120, 74, 83, 0x45606A);
    canvas.fillCircle(120 + _x * 32 / 127, 115 - _y * 32 / 127, 7, _theme_color);
    canvas.setFont(&BodyFont);
    char target[48];
    std::snprintf(target, sizeof(target), "Yaw %ld   Pitch %ld", std::lround(_pose.yaw / 10),
                  std::lround(_pose.pitch / 10));
    const char* message = target;
    if (!_chain_ready)
        message = "Chain unavailable";
    else if (!_radio_ready)
        message = "Radio unavailable";
    else if (!_joystick_id)
        message = "Connect Chain Joystick";
    else if (_send_failed)
        message = "Send failed";
    canvas.drawString(message, 120, 170);
    canvas.setFont(&SmallFont);
    canvas.drawString("A: center    PWR: exit", 120, 211);
    GetHAL().presentGfx();
}

void AppStackChanRemote::onClose()
{
    if (_radio_ready) GetHAL().endEspNow();
    if (_chain_ready) GetHAL().endChain();
    _radio_ready = _chain_ready = false;
}
