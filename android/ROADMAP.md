# Lumina Studio for Android — Development Roadmap

## Product definition

**Lumina Studio** is the official Android IDE and project runner for **Lumina Engine**. It is not a Love2D-compatible editor and must not introduce a parallel or fictional scripting API.

The framework's public scripting namespace is **`Lumina`**. Studio must expose, document, autocomplete, and execute the API that is actually implemented by Lumina Engine. New API functions may be proposed, but they must not appear as working features until implemented and tested in the engine.

## Current repository baseline

The current engine is a C++17 framework using SDL3, Lua through sol2, Box2D (optional), EnTT, and nlohmann/json.

Verified current Lua surface in `lua_api_reference.lua` and `src/scripting/ScriptEngine.cpp`:

- `Lumina.Log.Info/Warning/Error/Debug(message)`
- `Lumina.Input.GetKey/GetKeyDown/GetKeyUp(scancode)`
- `Lumina.Input.GetMouseButton/GetMouseButtonDown/GetMouseButtonUp(button)`
- `Lumina.Input.GetMousePosition()`, `GetMouseX()`, `GetMouseY()`
- `Lumina.Key` constants including Space, Escape, W/A/S/D, arrows, Enter, modifiers, and Alpha0–Alpha9
- `Lumina.Graphics.Sprite` with constructor and SetPosition, SetScale, SetRotation, SetRect, Draw
- `Lumina.Quit()`, `Lumina.GetWindowSize()`, `Lumina.GetTime()`
- Lifecycle callbacks `OnUpdate(dt)` and `OnRender()`

The root README also documents `Lumina.getVersion()`, but this function must be checked against the current binding implementation before Studio offers it as autocomplete. The API reference and implementation are the source of truth.

## Product goals

1. Create, open, organize, edit, save, and recover Lumina projects on Android.
2. Run a real Lumina project inside Studio using the native engine, not a mock runtime.
3. Keep editing and runtime preview integrated in one application.
4. Provide a touch-friendly interface that also works with a physical keyboard and mouse.
5. Make Lumina's real Lua API discoverable through syntax highlighting, autocomplete, docs, and examples.
6. Keep project files portable and avoid locking them to private Studio metadata.
7. Prioritize stability and performance on Android devices with limited memory.

## Future 3D development direction

Lumina's long-term development plan includes adding **3D capabilities** to the engine and exposing them through Lumina Studio. This is a future direction, not a feature available in the current baseline.

### Shader authoring philosophy

- **Developers will write and own their shaders.** Lumina will not aim to hide shader programming behind a collection of mandatory built-in or preset materials.
- The engine should provide the necessary rendering infrastructure to load, compile, validate, bind, and manage developer-authored shaders, with clear diagnostics when supported by the graphics backend.
- Studio should eventually provide shader-file editing support, syntax assistance where practical, shader diagnostics, and a workflow for assigning shaders to supported renderable resources.
- Keep shader language/backend details explicit and documented. Do not imply that one shader source automatically works across every graphics backend unless a real translation or compatibility layer exists.
- Example shaders may be provided as learning material, but they must remain editable examples rather than opaque defaults that developers are forced to use.

The 3D roadmap must be developed incrementally: first establish the engine's rendering architecture and resource contracts, then add 3D scene/rendering capabilities, and finally expose corresponding authoring and debugging tools in Studio. Do not add fictional 3D inspectors, material editors, or preview controls before the engine supports the underlying resources.

## Scripting language and API direction

Use **Luau as the language-design reference** for Lumina's Lua scripting experience. The goal is a developer-friendly API with clear conventions, optional gradual typing where it provides value, helpful diagnostics, strong autocomplete, discoverable types and members, and concise game-oriented workflows. Lumina remains its own API and runtime; do not claim Luau compatibility or silently replace the current Lua/sol2 runtime. Any Luau-inspired language feature must be evaluated for compatibility, implementation cost, and Android footprint before adoption.

API design principles:
- Keep common gameplay tasks concise and readable.
- Use consistent naming, predictable object/member access, and clear lifecycle conventions.
- Provide optional type annotations and static analysis as tooling capabilities, without making simple scripts cumbersome.
- Generate completion and documentation from verified engine bindings and an explicit API manifest.
- Distinguish implemented API from proposed APIs in the editor and documentation.
- Keep the scripting surface stable and small; add features based on real engine capabilities rather than speculative convenience wrappers.

## Godot-inspired product, UX, and lightweight direction

Use **Godot Editor as the primary interaction and workflow reference**, while keeping Lumina's own engine architecture, API, visual identity, and scope. Borrow its clarity and organization, not its implementation or APIs. Studio should remain lightweight: prioritize fast startup, low idle memory use, responsive editing, modular panels, and progressive disclosure of advanced tools. Avoid heavyweight editor subsystems until the engine and user workflows need them.

### Principles to borrow

- A compact, responsive editor shell with fast startup and low memory overhead.
- Modular panels and services that can be loaded or activated only when needed.
- Progressive disclosure: keep the default workspace simple and reveal advanced tools when requested.
- A project manager with recent projects, create/open/import actions, and project templates.
- A dock-based workspace with a central work area and collapsible side/bottom panels.
- A left dock for project files and, when a real scene system exists, a scene/node tree.
- A central editor area with tabs for scripts and other supported resources.
- A right-side Inspector that displays editable properties for the currently selected supported resource/object.
- A bottom panel for Output, Debugger, Errors, Search, and other tools.
- A clear top toolbar for project/run controls, runtime state, and editor navigation.
- Context-sensitive menus, keyboard shortcuts, drag-and-drop where practical, and searchable commands.
- A consistent workflow where selecting a file, scene, node, or resource updates the Inspector and contextual tools.
- Integrated documentation and API discovery.

### Proposed Studio workspace

**Top toolbar**
- Project name and current workspace.
- Save and editor navigation.
- Run, pause, stop, and restart controls once the real runtime is connected.
- Device/preview options only when implemented.

**Left dock**
- FileSystem: project folders and assets.
- Scene Tree: reserved for a future Lumina scene/node model. Do not simulate a scene tree using arbitrary files.
- Search/filter and file creation actions.

**Center**
- Script editor as the first-class workspace.
- Multiple tabs and split editing when practical.
- Runtime preview as a switchable tab/panel after SDL3 embedding is stable.
- Future scene editor only after the engine has an actual scene representation and serialization format.

**Right dock**
- Inspector for project settings and selected supported resources.
- Resource details and contextual documentation.
- Future node properties only when backed by real engine objects and properties.

**Bottom panel**
- Output/Console.
- Errors and warnings.
- Debugger/runtime status.
- Search results and resource import messages.
- Performance monitor when its measurements are reliable.

### Android-first adaptation

Godot's desktop layout should be adapted rather than squeezed onto a phone:

- On phones, use navigable panels or drawers and a focused editor view; avoid showing every dock simultaneously.
- On tablets and landscape screens, support a multi-panel layout with resizable/collapsible docks.
- Keep Run/Stop and Save reachable without covering the code editor.
- Support touch gestures and large enough hit targets, while retaining keyboard shortcuts and mouse workflows.
- Preserve panel visibility, layout, open tabs, and selected project between sessions.
- Let users switch quickly between Script, Files, Preview, and Output workspaces.
- Prefer a clean default layout; expose advanced panels progressively.

### Staged adoption

1. **First:** project manager, file-system dock, script tabs, central editor, bottom output panel, top run toolbar.
2. **Next:** Inspector for project settings and supported resources, command/search palette, keyboard shortcuts, asset preview.
3. **After real runtime:** embedded game preview, debugger, runtime status, performance panel.
4. **Only after engine support exists:** scene tree, node-based scene editing, node inspector, visual scene serialization, resource import pipeline.

### Important boundary

The current Lumina engine does not yet provide a complete Godot-like scene/node editor model. Do not invent a fake Scene Tree, Node Inspector, signal system, or visual scene editor in Studio. If these become desired engine features, design and implement them in Lumina Engine first, then expose them in Studio. The editor must reflect the real capabilities of the framework.

## Explicit non-goals for this stage

- No APK export or game packaging.
- No user-facing APK compilation.
- No cloud build service.
- No full visual scene editor.
- No asset marketplace or online collaboration.
- No fake implementation of engine features that do not exist yet.

## Target architecture

- **Android shell:** Kotlin Activity, project/workspace UI, editor, settings, lifecycle coordination.
- **Native host:** SDL3 Android Java activity/host and SDL Android lifecycle integration.
- **JNI boundary:** a small, explicit Kotlin/Java-to-C++ bridge for start, pause, resume, stop, resize, and log/event delivery.
- **Native runtime:** Lumina Engine built for Android ABIs with the NDK and CMake.
- **Scripting:** existing Lua/sol2 ScriptEngine, loading the selected project's configured entry script.
- **Project system:** app-private workspace initially, with a future Storage Access Framework import/export workflow.
- **Editor services:** syntax, completion, diagnostics, file navigation, and console, separated from Activity UI code.

The current engine owns SDL initialization, window creation, and a blocking `Engine::Run()` loop. That desktop lifecycle cannot simply be called from a regular Activity. Android integration must be designed around SDL3's Android host and lifecycle, and the engine must be adapted so Android surface/lifecycle events are handled safely. Do not run a second competing SDL event loop.

## Phase 1 — Android foundation and project system

- Finish Gradle/Kotlin application structure and Android Studio setup.
- Keep workspace in app-private storage for the first iteration.
- Create, rename, duplicate, open, and delete projects with confirmation.
- Create nested folders and files; rename and delete files safely.
- Define and validate `lumina.project` metadata: project name, engine compatibility/version, entry script, and optional display settings.
- Prevent path traversal and unsafe file names.
- Save atomically; preserve unsaved edits and recover after process death where feasible.
- Add recent projects, empty states, and actionable error messages.
- Add project import/export as ordinary project archives only if it can be done without APK packaging.

**Acceptance:** a project can be created, closed, reopened, edited, and recovered without losing files.

## Phase 2 — Code editor

- Design the Lua authoring experience around Luau-inspired clarity and tooling, while preserving the actual Lumina Lua runtime and API.
- Evaluate optional gradual type annotations, type-aware completion, and static diagnostics as editor features before considering runtime-language changes.
- Multi-tab editor with dirty-state indicators.
- Lua syntax highlighting first; C/C++ and JSON later.
- Line numbers, current-line highlight, indentation, bracket pairing, auto-indent, and horizontal scrolling.
- Undo/redo, find/replace, go-to-line, select-line, and clipboard support.
- Autocomplete driven by the verified Lumina API manifest and project symbols.
- Hover/help panel or documentation drawer for Lumina symbols.
- Diagnostics model with file, line, column, severity, and message.
- Touch-friendly toolbar plus physical keyboard shortcuts.
- Editor state restoration when switching files or returning from runtime.

Prefer a maintained editor component/library only after checking Android compatibility, license, maintenance, and memory cost. Do not build a fragile syntax editor from a plain EditText if a suitable embedded editor is available.

**Acceptance:** edit a multi-file Lua project, navigate it, search it, and retain changes across app lifecycle events.

## Phase 3 — Android native build and SDL3 host

- Add NDK and CMake configuration for Android.
- Pin compatible SDL3 Android dependency/version and document the source of the dependency.
- Integrate SDL3's supported Android Activity/host model.
- Build Lumina and its required native dependencies for supported Android ABIs.
- Audit all dependencies and CMake options for Android compatibility.
- Replace desktop-only dependency discovery assumptions where necessary.
- Audit filesystem paths, asset loading, logging, threading, and library loading.
- Support surface creation/destruction, pause/resume, resize/orientation, and app termination.
- Ensure only one owner controls SDL initialization and event processing.
- Separate engine initialization, frame stepping, and shutdown where needed, while preserving desktop behavior.
- Keep desktop entry points and Android entry points cleanly separated.

**Acceptance:** a minimal native Lumina Android host starts, renders a clear color/test frame, responds to lifecycle events, and shuts down without leaks or crashes.

## Phase 4 — Runtime bridge and project loading

Define a narrow bridge with explicit operations such as:

- `nativeCreate(projectPath, entryScript)`
- `nativePause()`
- `nativeResume()`
- `nativeResize(width, height)`
- `nativeStop()`
- `nativeGetState()`

Names are proposals, not existing exported functions. Final signatures must be designed to avoid passing unstable Java objects into engine internals.

- Start the native runtime with the selected project and entry script.
- Load Lua using Lumina's existing ScriptEngine.
- Route native logs and Lua errors to Studio's console.
- Propagate fatal initialization/runtime state to Kotlin.
- Stop cleanly and release SDL, renderer, textures, Lua, physics, and project resources.
- Ensure repeated Run/Stop cycles do not leak or leave stale pointers.
- Do not execute untrusted project code in a way that exposes Studio's private files or Android permissions.

**Acceptance:** pressing Run executes the selected project's actual `main.lua` using Lumina, and Stop returns to the editor reliably.

## Phase 5 — Embedded preview and debugging

- Runtime preview hosted in Studio using the SDL-supported Android surface strategy.
- Clear editor/preview navigation and a dedicated run toolbar.
- Run, stop, restart, pause/resume.
- Console with severity filters, timestamps, copy, and clear.
- Lua compile/load/runtime errors with file and line when available.
- Native logs separated from script logs.
- FPS and frame-time display, with optional memory stats when reliable.
- Preserve editor state and avoid Activity recreation destroying a running project unexpectedly.
- Touch input forwarding and configurable on-screen controls where appropriate.

**Acceptance:** edit a project, run it, inspect logs/errors, stop it, edit again, and rerun without leaving Studio.

## Phase 6 — Lumina API integration

- Generate or maintain a machine-readable API manifest from the real engine bindings/reference.
- Use the manifest for Lua completion, symbol lookup, docs, and API version compatibility.
- Keep C++ namespace `Lumina` and Lua global table `Lumina` consistent.
- Document lifecycle callbacks `OnUpdate(dt)` and `OnRender()` only while those remain the engine's actual callback names.
- Include verified examples for logging, input, sprites, time, and window size.
- Mark planned APIs separately from implemented APIs.
- Add compatibility checks between project metadata and engine runtime.
- Add API tests that compare documented symbols with registered Lua bindings.

**Acceptance:** every symbol Studio suggests is implemented and callable in the bundled Lumina runtime, or is clearly labelled planned/unavailable.

## Phase 7 — Developer tools

Prioritize after Run/Stop and the editor are stable:

- File/resource explorer with nested directories.
- Asset preview for images and audio.
- Project settings editor backed by validated metadata.
- Scene/resource inspector only for systems that actually exist in Lumina.
- Templates and sample projects using the real API.
- Integrated API reference and getting-started guide.
- Optional project diagnostics and resource validation.
- Extension/plugin architecture only after core interfaces stabilize.

Do not create a visual scene editor around a scene system that the engine does not yet implement.

## Phase 8 — Performance, reliability, and accessibility

- Set measurable budgets for cold start, idle memory, project load, typing latency, and runtime overhead.
- Keep editor services modular and avoid initializing heavyweight tools until needed.
- Profile cold start, project load, editor typing latency, runtime frame time, and memory.
- Avoid reading/writing entire projects on the UI thread.
- Use bounded log buffers and avoid unbounded console memory growth.
- Handle low-memory callbacks and background/foreground transitions.
- Test portrait/landscape, tablet/phone layouts, keyboard, mouse, touch, and gamepad where supported.
- Test app process death, storage exhaustion, malformed project metadata, missing assets, and invalid Lua.
- Provide clear recovery paths rather than silently deleting or overwriting data.

**Acceptance:** stable repeated editing and runtime sessions on a lower/mid-range Android device and a tablet.

## Phase 9 — Validation and release readiness (without APK export)

- Unit tests for project metadata, path validation, file operations, and API manifest.
- Native tests for runtime start/stop and lifecycle transitions where practical.
- Instrumented Android tests for project creation/editing and Activity lifecycle.
- Smoke test projects for logging, input, sprite rendering, and Lua errors.
- Build checks for each selected Android ABI.
- CI checks for formatting, Kotlin compilation, C++ compilation, and tests.
- Document Android Studio, JDK, SDK, NDK, CMake, and SDL3 setup.
- Maintain a known-limitations section.

**Acceptance:** the Android Studio project builds and runs on a real device/emulator. This does not include generating or distributing game APKs.

## Suggested project layout

Adapt this to the repository's existing layout instead of moving engine files unnecessarily:

```
android/
  app/
    src/main/
      java/org/lumina/studio/
      cpp/
        CMakeLists.txt
        jni_bridge.cpp
        android_runtime.cpp
      AndroidManifest.xml
  README.md
  ROADMAP.md
studio/
  editor/
  projects/
  explorer/
  console/
  preview/
  settings/
docs/
  android/
  api/
examples/
```

## Milestone sequence

1. Complete Android project/workspace foundation.
2. Deliver a usable Lua editor.
3. Build and launch a minimal SDL3 Android host.
4. Integrate Lumina native runtime and lifecycle.
5. Execute real Lumina Lua projects.
6. Embed preview and console/debugging.
7. Integrate API completion/docs and developer tools.
8. Optimize, test, and document.

Each milestone must have a small reviewable PR/commit set and a reproducible acceptance test. Do not mark a feature complete because a button or screen exists; it is complete only when its underlying behavior works.

## First vertical-slice target

The first end-to-end demonstration should be deliberately small:

1. Open Lumina Studio.
2. Create a project.
3. Edit `main.lua` using the **Lumina** API.
4. Call `Lumina.Log.Info(...)`.
5. Implement `OnUpdate(dt)` and `OnRender()`.
6. Press Run.
7. See the native Lumina runtime render inside Studio.
8. See logs and errors in the Studio console.
9. Stop and return to the editor.

No APK export is required for this milestone.
