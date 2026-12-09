#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>

using namespace geode::prelude;
using SteadyClock = std::chrono::steady_clock;

// SFA v0.1.0 prototype:
// - Detects consecutive fast presses while this PlayerObject is a ship.
// - Applies a small, configurable velocity damping during the short assist window.
// - Does not generate clicks, hold/release buttons, or move the player automatically.
class $modify(SFAPlayerObject, PlayerObject) {
    struct Fields {
        bool hasPreviousPress = false;
        std::uint8_t fastPressCount = 0;
        SteadyClock::time_point previousPress{};
        SteadyClock::time_point assistUntil{};
    };

    void pushButton(PlayerButton button) {
        auto* mod = Mod::get();

        if (mod->getSettingValue<bool>("enabled") && m_isShip) {
            const auto now = SteadyClock::now();
            const auto detectionWindow = std::chrono::milliseconds(
                std::clamp<std::int64_t>(
                    mod->getSettingValue<std::int64_t>("spam-window-ms"), 60, 300
                )
            );

            if (m_fields->hasPreviousPress) {
                const auto elapsed = now - m_fields->previousPress;
                if (elapsed <= detectionWindow) {
                    m_fields->fastPressCount = static_cast<std::uint8_t>(
                        std::min<int>(m_fields->fastPressCount + 1, 3)
                    );
                } else {
                    m_fields->fastPressCount = 1;
                }
            } else {
                m_fields->fastPressCount = 1;
                m_fields->hasPreviousPress = true;
            }

            m_fields->previousPress = now;

            // Activate after a pair of quick presses; keep refreshing the window
            // while the player continues tapping at the detected rhythm.
            if (m_fields->fastPressCount >= 2) {
                const auto tail = std::chrono::milliseconds(
                    std::clamp<std::int64_t>(
                        mod->getSettingValue<std::int64_t>("assist-tail-ms"), 100, 600
                    )
                );
                m_fields->assistUntil = now + tail;
            }
        } else {
            m_fields->hasPreviousPress = false;
            m_fields->fastPressCount = 0;
            m_fields->assistUntil = SteadyClock::time_point{};
        }

        // Always forward the original input unchanged.
        PlayerObject::pushButton(button);
    }

    void update(float dt) {
        // Preserve vanilla movement first; only then adjust the next physics step.
        PlayerObject::update(dt);

        if (!Mod::get()->getSettingValue<bool>("enabled") || !m_isShip) {
            if (!m_isShip) {
                m_fields->hasPreviousPress = false;
                m_fields->fastPressCount = 0;
                m_fields->assistUntil = SteadyClock::time_point{};
            }
            return;
        }

        if (SteadyClock::now() >= m_fields->assistUntil) {
            return;
        }

        const double strength = std::clamp(
            Mod::get()->getSettingValue<double>("stability-strength"), 0.0, 2.5
        );
        if (strength <= 0.0) {
            return;
        }

        // Exponential damping is frame-time aware, so behavior is less dependent
        // on the device's frame rate. Clamp dt to avoid large corrections on stalls.
        const float safeDt = std::clamp(dt, 0.0f, 0.05f);
        const double retain = std::exp(-strength * static_cast<double>(safeDt));
        m_yVelocity = static_cast<decltype(m_yVelocity)>(m_yVelocity * retain);
    }
};
