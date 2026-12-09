#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>

using namespace geode::prelude;
using SFASteadyClock = std::chrono::steady_clock;

// Straight Fly Assistant v1.0.0
//
// The assist is deliberately limited to the normal Jump input while the player
// is in ship mode. It never synthesizes presses/releases and never sets the
// player's position or target height. It applies a small, frame-rate-aware
// damping factor to the current vertical velocity after a qualifying tap run.
class $modify(SFAPlayerObject, PlayerObject) {
    struct Fields {
        bool hasPreviousShipPress = false;
        std::uint8_t consecutiveFastPresses = 0;
        SFASteadyClock::time_point previousShipPress{};
        SFASteadyClock::time_point assistUntil{};
    };

    void resetSFAState() {
        m_fields->hasPreviousShipPress = false;
        m_fields->consecutiveFastPresses = 0;
        m_fields->previousShipPress = SFASteadyClock::time_point{};
        m_fields->assistUntil = SFASteadyClock::time_point{};
    }

    bool pushButton(PlayerButton button) {
        // Keep vanilla input handling authoritative and preserve its result.
        const bool accepted = PlayerObject::pushButton(button);
        if (!accepted) {
            return false;
        }

        auto* mod = Mod::get();
        const bool enabled = mod->getSettingValue<bool>("enabled");

        // Ignore unrelated buttons. If the player leaves ship mode (or the
        // feature is switched off), discard the old tap sequence immediately.
        if (!enabled || !m_isShip || m_isDead) {
            resetSFAState();
        } else if (button == PlayerButton::Jump) {
            const auto now = SFASteadyClock::now();
            const auto windowMs = std::clamp<std::int64_t>(
                mod->getSettingValue<std::int64_t>("spam-window-ms"), 60, 300
            );
            const auto requiredPresses = std::clamp<std::int64_t>(
                mod->getSettingValue<std::int64_t>("activation-taps"), 2, 5
            );

            if (m_fields->hasPreviousShipPress) {
                const auto elapsed = now - m_fields->previousShipPress;
                if (elapsed <= std::chrono::milliseconds(windowMs)) {
                    m_fields->consecutiveFastPresses = static_cast<std::uint8_t>(
                        std::min<std::int64_t>(
                            static_cast<std::int64_t>(m_fields->consecutiveFastPresses) + 1,
                            requiredPresses
                        )
                    );
                } else {
                    m_fields->consecutiveFastPresses = 1;
                }
            } else {
                m_fields->consecutiveFastPresses = 1;
                m_fields->hasPreviousShipPress = true;
            }

            m_fields->previousShipPress = now;

            if (m_fields->consecutiveFastPresses >= requiredPresses) {
                const auto tailMs = std::clamp<std::int64_t>(
                    mod->getSettingValue<std::int64_t>("assist-tail-ms"), 80, 500
                );
                m_fields->assistUntil = now + std::chrono::milliseconds(tailMs);
            }
        }

        return accepted;
    }

    void update(float dt) {
        auto* mod = Mod::get();

        if (!mod->getSettingValue<bool>("enabled") || !m_isShip || m_isDead) {
            resetSFAState();
            PlayerObject::update(dt);
            return;
        }

        const auto now = SFASteadyClock::now();
        if (now < m_fields->assistUntil) {
            const double strength = std::clamp(
                mod->getSettingValue<double>("stability-strength"), 0.0, 2.0
            );

            if (strength > 0.0) {
                // Apply a modest exponential damping before vanilla physics runs.
                // Clamping dt prevents a long frame stall from causing a large jump
                // in the correction. The same formula scales across frame rates.
                const float safeDt = std::clamp(dt, 0.0f, 0.05f);
                const double retention = std::exp(-strength * static_cast<double>(safeDt));
                m_yVelocity = static_cast<decltype(m_yVelocity)>(m_yVelocity * retention);
            }
        }

        PlayerObject::update(dt);
    }
};
