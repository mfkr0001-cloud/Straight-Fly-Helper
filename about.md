# Straight Fly Assistant

Straight Fly Assistant is a standalone Android Geode mod for Geometry Dash 2.2091 and Geode SDK 6.1.0.

## v1.0.0

- Ship-only rapid-tap detection.
- Configurable activation tap count.
- Configurable tap detection window and assist duration.
- Frame-rate-aware vertical-velocity damping, applied before vanilla player physics.
- Reset handling when the mod is disabled, the player leaves ship mode, or the player dies.
- Original input events are forwarded unchanged. The mod does not create presses/releases, set a target position, or auto-fly.

## Settings

- **Enable Straight Fly Assist** — master switch; disabled by default.
- **Stability strength** — amount of vertical-velocity damping while active.
- **Rapid-tap detection window** — maximum interval between consecutive ship taps.
- **Taps required to activate** — number of consecutive quick taps required.
- **Assist duration after last tap** — how long the damping remains active.

Start with low strength and test in Practice Mode. This release requires real-device tuning; it is not a guarantee of improved performance in every ship section or at every frame rate.
