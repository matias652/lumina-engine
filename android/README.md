# Lumina Studio for Android

This directory contains the Android Studio application shell for Lumina Engine.

## Product direction

Lumina Studio is the official Android IDE for **Lumina Engine**. Its scripting API is the engine's own **Lumina** API (Lua global table `Lumina`). The scripting experience takes language-design cues from **Luau**, while preserving Lumina's actual Lua/sol2 runtime and API. The editor's workflow and interface take usability cues from **Godot Editor**, adapted for Android and designed to remain lightweight, responsive, and memory-conscious.

Studio must only autocomplete and document symbols verified in the engine bindings and `lua_api_reference.lua`. Luau-inspired features such as optional typing or deeper static analysis are design goals to evaluate, not claims of current implementation or full Luau compatibility.

The long-term engine direction also includes 3D support. Developers will author their own shaders; Lumina is intended to provide the rendering infrastructure and Studio tooling around those shaders rather than requiring opaque built-in shader presets. This is a future plan, not a claim that 3D support is already implemented.

See [ROADMAP.md](ROADMAP.md) for the complete phased plan, architecture, acceptance criteria, and explicit non-goals.

## Current MVP

- Native Android project browser and workspace stored in app-private storage.
- Create projects from a minimal Lua template.
- Create, open and save project files.
- Monospace code editor suitable for phones and tablets.
- Dark Lumina Studio interface.

## Open

Open this `android/` directory in Android Studio, install Android SDK 35 and JDK 17, then run the `app` configuration on an Android device or emulator.

## Runtime integration status

The current desktop engine owns SDL initialization, window creation and a blocking main loop. It cannot safely be called from a regular Android Activity yet. The Android port must use SDL3's Android host/lifecycle and a dedicated native bridge, without creating a competing SDL event loop. The next integration milestone is to port the SDL3 Android Java host/lifecycle, build the engine as an Android native shared library with the NDK, and pass the selected project's entry script into the native runtime.

The Run action currently saves the project and reports this missing native bridge honestly. It does not pretend to launch a game.

APK generation/export and user-facing APK compilation are out of scope for this stage.
