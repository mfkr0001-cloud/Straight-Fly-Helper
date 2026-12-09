# Straight Fly Assistant

An Android Geode mod prototype for Geometry Dash 2.2091 / Geode 6.1.0.

## What v0.1.0 does

- Detects consecutive fast presses while the player is in ship mode.
- Applies configurable, frame-time-aware damping to vertical ship velocity for a short period after rapid tapping is detected.
- Leaves the player's actual button presses and releases untouched.
- Does not draw trajectories, generate inputs, auto-fly, or move the player to a target position.

## Settings

- **Enable Straight Fly Assist** — master switch.
- **Stability strength** — amount of vertical-velocity damping while the assist is active. Start near the default and adjust in small increments.
- **Rapid-tap detection window** — maximum time between consecutive presses for the assist to activate.
- **Assist duration after last tap** — how long damping remains active after the latest qualifying press.

This is an experimental first build. The settings and behavior need in-game testing on the target Android Geometry Dash build. Begin with low strength and use Practice Mode while tuning it.

## Build

Use Geode SDK v6.1.0 and build Android32 or Android64:

```sh
geode build -p android32
geode build -p android64
```

The repository includes a GitHub Actions workflow that builds both Android architectures.
