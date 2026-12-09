# Straight Fly Assistant (SFA) — v1.0.0 source

Standalone Geode mod for Geometry Dash 2.2091 / Geode SDK 6.1.0.

## Before building

As requested, the mod version in `mod.json` is intentionally left at `v0.1.0` for you to change yourself. Set it to `v1.0.0` before building/releasing.

## What's included in v1.0.0

- Fixed the CMake setup: the Geode SDK is now added with `add_subdirectory()` before `setup_geode_mod()` is called. This fixes the previous `Unknown CMake command "setup_geode_mod"` configure error.
- The assist only counts the `PlayerButton::Jump` input while the player is in ship mode.
- Added a configurable number of consecutive quick taps required to activate the assist.
- Added bounds checking for all tuning values.
- Applies frame-rate-aware vertical-velocity damping before vanilla ship physics updates.
- Clears the tap sequence when the feature is disabled, the player dies, or the player leaves ship mode.
- The feature is disabled by default so the player's normal controls are unchanged until enabled.
- Keeps the original game press/release handling; it does not generate inputs or auto-fly.

## Android builds

The GitHub Actions workflow builds both Android architectures:

- `Android32` / `armeabi-v7a` — use this for a 32-bit Geometry Dash installation.
- `Android64` / `arm64-v8a` — use this for a 64-bit Geometry Dash installation.

Open **Actions**, select the latest successful build, and download the `SFA-Android32` or `SFA-Android64` artifact. Install the `.geode` file through Geode.

## First in-game test

1. Enable the mod in Geode settings.
2. Keep `Stability strength` low at first (default `0.55`).
3. Test in Practice Mode in a ship section.
4. Adjust the rapid-tap window and required tap count before increasing strength.
5. Disable the assist immediately if the ship feels less responsive.

This is a first v1.0 release candidate and still requires testing on the target Android device. A successful source build does not by itself prove the physics feel is correct in-game.
