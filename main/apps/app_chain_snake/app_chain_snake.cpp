/*
 * SPDX-License-Identifier: MIT
 */
#include "app_chain_snake.h"

#include <assets/assets.h>

using chain_snake::Link;
using chain_snake::State;

namespace {
constexpr std::uint32_t PollMs         = 30;
constexpr std::uint32_t MaxSampleAgeMs = 300;
constexpr std::uint32_t FrameRetryMs   = 180;
constexpr std::uint32_t BlinkMs        = 340;

const ChainDeviceSnapshot* findDevice(const ChainSnapshot& snapshot, ChainDeviceKind kind, std::uint32_t preferred)
{
    const ChainDeviceSnapshot* first = nullptr;
    for (const auto* side : {&snapshot.left, &snapshot.right}) {
        for (const auto& device : *side) {
            if (device.kind != kind) continue;
            if (device.id == preferred) return &device;
            if (!first) first = &device;
        }
    }
    return first;
}
}  // namespace

AppChainSnake::AppChainSnake()
{
    auto& info    = setAppInfo();
    info.name     = "Chain Snake";
    info.icon     = const_cast<gfx_image_dsc_t*>(&image_app_chain_snake);
    info.userData = &_themeColor;
}

void AppChainSnake::onOpen()
{
    auto& hal = GetHAL();
    if (!hal.setDisplayRenderer(DisplayRenderer::Gfx)) {
        close();
        return;
    }
    const auto now = hal.millis();
    _game.reset(now);
    _view   = {};
    _monoId = _stickId = 0;
    _stickPressed      = false;
    _submitted.reset();
    _polledAt   = now - PollMs;
    _chainReady = hal.beginChain();
    _view.update(_game, _chainReady ? Link::Scanning : Link::Unavailable);
}

void AppChainSnake::onRunning()
{
    auto& hal = GetHAL();
    hal.updateButtonStates();
    if (hal.btnPwr.wasPressed()) {
        close();
        return;
    }
    const bool action = hal.btnA.wasPressed();
    if (!_chainReady || (!action && hal.millis() - _polledAt < PollMs)) return;
    const auto snapshot = hal.getChainSnapshot();
    const auto now      = hal.millis();
    _polledAt           = now;

    const auto* joystick = findDevice(snapshot, ChainDeviceKind::Joystick, _stickId);
    const auto* stick    = joystick ? std::get_if<ChainJoystickData>(&joystick->data) : nullptr;
    if (stick && (!snapshot.initialScanComplete || !stick->axesReadAt || now - stick->axesReadAt > MaxSampleAgeMs)) {
        stick = nullptr;
    }
    const auto stickId      = stick ? joystick->id : 0;
    const bool stickChanged = stickId != _stickId;
    _stickId                = stickId;
    // A held switch on a newly attached stick must be released before it can resume a game.
    const bool stickClick = stick && !stickChanged && stick->pressed && !_stickPressed;
    _stickPressed         = stick && stick->pressed;
    if (!stick || stickChanged) _game.pause();
    if (stick) {
        if (action || stickClick) {
            _game.press(now);
            _steppedAt = now;
        }
        if (_game.state() == State::Playing) {
            _game.steer(stick->x, stick->y);
            if (now - _steppedAt >= _game.stepIntervalMs()) {
                _game.step();
                _steppedAt = now;
            }
        }
    }

    const auto link = stick ? Link::Connected : (snapshot.initialScanComplete ? Link::NeedJoystick : Link::Scanning);
    _view.update(_game, link);
    updateMono(snapshot, now);
}

void AppChainSnake::updateMono(const ChainSnapshot& snapshot, std::uint32_t now)
{
    const auto* display = findDevice(snapshot, ChainDeviceKind::Mono, _monoId);
    const auto monoId   = display ? display->id : 0;
    if (_monoId != monoId) _submitted.reset();
    _monoId = monoId;
    if (!display) return;
    const auto& mono   = std::get<ChainMonoData>(display->data);
    const bool blink   = _stickId && (_game.state() == State::Playing || _game.state() == State::Ready);
    const auto rows    = _game.frame(!blink || (now / BlinkMs) % 2 == 0);
    const bool matched = mono.frameWrittenAt && mono.mode == 0 && mono.rows == rows;
    if (!_submitted || *_submitted != rows || (!matched && now - _submittedAt >= FrameRetryMs)) {
        if (GetHAL().setChainMonoFrame(_monoId, rows)) {
            _submitted   = rows;
            _submittedAt = now;
        }
    }
}

void AppChainSnake::onClose()
{
    if (_chainReady) GetHAL().endChain();
    _chainReady = false;
}
