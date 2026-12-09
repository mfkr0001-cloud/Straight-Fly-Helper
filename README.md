# Straight Fly Assistant (SFA)

Standalone Geode mod project for Geometry Dash 2.2091, Geode SDK 6.1.0, Android.

## Upload to GitHub

1. Create a new empty GitHub repository.
2. Upload the **contents** of this folder (not the folder wrapper) to the repository root.
3. Open the **Actions** tab. The workflow builds Android32 and Android64.
4. Download the `SFA-Android32` artifact for a 32-bit Geometry Dash install, or `SFA-Android64` for a 64-bit install.
5. Install the resulting `.geode` file through Geode.

## Important

This ZIP is a source project, not a precompiled `.geode` binary. The build has not been run in this environment because the Geode SDK / Android NDK toolchain is not installed here. The first GitHub Actions result is the compile check. If the action reports an error, share the complete failing log so the exact issue can be fixed.
