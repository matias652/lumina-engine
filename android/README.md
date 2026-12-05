# Lumina Studio for Android

This directory contains the Android Studio application shell for Lumina Engine.

## Current MVP

- Native Android project browser and workspace stored in app-private storage.
- Create projects from a minimal Lua template.
- Create, open and save project files.
- Monospace code editor suitable for phones and tablets.
- Dark Lumina Studio interface.

## Open

Open this `android/` directory in Android Studio, install Android SDK 35 and JDK 17, then run the `app` configuration on an Android device or emulator.

## Runtime integration status

The current desktop engine owns SDL initialization, window creation and a blocking main loop. It cannot safely be called from a regular Android Activity yet. The next integration milestone is to port the SDL3 Android Java host/lifecycle, build the engine as an Android native shared library with the NDK, and pass the selected project's entry script into the native runtime.

The Run action currently saves the project and reports this missing native bridge honestly. It does not pretend to launch a game.

APK generation/export and user-facing APK compilation are out of scope for this stage.
