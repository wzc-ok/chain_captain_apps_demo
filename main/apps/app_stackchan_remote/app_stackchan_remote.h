/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include "remote_pose.h"
#include <mooncake.h>

class AppStackChanRemote : public mooncake::AppAbility {
public:
    AppStackChanRemote();
    void onOpen() override;
    void onRunning() override;
    void onClose() override;

private:
    std::uint32_t _theme_color = 0x54BCA6;
    stackchan_remote::Pose _pose;
    bool _chain_ready          = false;
    bool _radio_ready          = false;
    bool _commanded            = false;
    bool _send_failed          = false;
    std::uint32_t _joystick_id = 0;
    std::uint32_t _sample_at   = 0;
    std::uint32_t _polled_at   = 0;
    std::uint32_t _sent_at     = 0;
    int _x                     = 0;
    int _y                     = 0;

    void draw();
};
