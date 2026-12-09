/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace stackchan_remote {

inline constexpr std::uint8_t Channel    = 1;
inline constexpr std::uint8_t ReceiverId = 1;
inline constexpr int DeadZone            = 12;

struct Pose {
    // The StackChan receiver expects tenths of a degree.
    float yaw   = 0;
    float pitch = 450;

    void advance(int x, int y, std::uint32_t elapsedMs)
    {
        const auto deflection = [](int axis) {
            const int travel = std::max(0, std::abs(axis) - DeadZone);
            return (axis < 0 ? -travel : travel) / static_cast<float>(127 - DeadZone);
        };
        const float seconds = std::min(elapsedMs, std::uint32_t{150}) / 1000.0F;
        yaw                 = std::clamp(yaw - deflection(x) * 900.0F * seconds, -1280.0F, 1280.0F);
        pitch               = std::clamp(pitch + deflection(y) * 450.0F * seconds, 50.0F, 850.0F);
    }

    std::array<std::uint8_t, 8> packet() const
    {
        const auto yaw_wire           = static_cast<std::uint16_t>(std::lround(yaw));
        const auto pitch_wire         = static_cast<std::uint16_t>(std::lround(pitch));
        constexpr std::uint16_t Speed = 600;
        return {ReceiverId,
                static_cast<std::uint8_t>(yaw_wire),
                static_cast<std::uint8_t>(yaw_wire >> 8),
                static_cast<std::uint8_t>(pitch_wire),
                static_cast<std::uint8_t>(pitch_wire >> 8),
                static_cast<std::uint8_t>(Speed & 0xff),
                static_cast<std::uint8_t>(Speed >> 8),
                0};
    }
};

}  // namespace stackchan_remote
