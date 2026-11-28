# Scripting Guide

Lumina Engine embeds Lua through sol2 when scripting support is available.

## Loading a script

The sandbox executable accepts a script path:

```bash
./LuminaEngineExample path/to/main.lua
```

A project script can define these optional callbacks:

- `OnUpdate(dt)`: called once per frame with delta time in seconds.
- `OnRender()`: called after the engine clears the frame.

## Input

Keyboard functions accept SDL scancode constants exposed under `Lumina.Key`.

```lua
if Lumina.Input.GetKey(Lumina.Key.W) then
    -- W is held
end

if Lumina.Input.GetKeyDown(Lumina.Key.Space) then
    -- Space was pressed this frame
end
```

Mouse button identifiers follow SDL's 1-based numbering: 1 = left, 2 = middle, 3 = right.

```lua
if Lumina.Input.GetMouseButton(1) then
    -- Left mouse button is held
end

local x, y = Lumina.Input.GetMousePosition()
```

## Logging and engine control

```lua
Lumina.Log.Info("Hello from Lua")
local width, height = Lumina.GetWindowSize()
Lumina.Quit()
```
