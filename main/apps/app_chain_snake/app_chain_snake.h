/*
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include "view/view.h"
#include <hal/hal.h>
#include <mooncake.h>
#include <optional>

class AppChainSnake : public mooncake::AppAbility {
public:
    AppChainSnake();
    void onOpen() override;
    void onRunning() override;
    void onClose() override;

private:
    std::uint32_t _themeColor = 0xA9E891;
    chain_snake::SnakeGame _game;
    chain_snake::SnakeView _view;
    bool _chainReady           = false;
    bool _stickPressed         = false;
    std::uint32_t _monoId      = 0;
    std::uint32_t _stickId     = 0;
    std::uint32_t _polledAt    = 0;
    std::uint32_t _steppedAt   = 0;
    std::uint32_t _submittedAt = 0;
    std::optional<ChainMonoFrame> _submitted;

    void updateMono(const ChainSnapshot& snapshot, std::uint32_t now);
};
