#pragma once

#include <string>
#include <memory>
#include <cstdint>

// Forward declarations
struct SDL_Window;
struct SDL_Renderer;

#ifdef LUA_AVAILABLE
namespace Lumina {
    class ScriptEngine;
}
#endif

namespace Lumina {

class Engine {
public:
    Engine();
    ~Engine();

    bool Initialize(const std::string& windowTitle = "Lumina Engine",
                    int width = 1280, int height = 720);
    void Run();
    void Shutdown();

    bool IsRunning() const noexcept { return m_isRunning; }
    int GetWidth() const noexcept { return m_width; }
    int GetHeight() const noexcept { return m_height; }

#ifdef LUA_AVAILABLE
    bool LoadScript(const std::string& filename);
#endif

private:
    bool m_isRunning;
    bool m_isInitialized;
    bool m_sdlInitialized;
    int m_width;
    int m_height;
    std::string m_windowTitle;

    SDL_Window* m_window;
    SDL_Renderer* m_renderer;

#ifdef BOX2D_AVAILABLE
    void* m_physicsWorld;
#endif

#ifdef LUA_AVAILABLE
    std::unique_ptr<ScriptEngine> m_scriptEngine;
#endif

    uint64_t m_lastFrameTime;
    float m_deltaTime;

    void ProcessEvents();
    void Update(float deltaTime);
    void Render();
    float CalculateDeltaTime();
};

} // namespace Lumina
