#include "LuminaEngine/core/Engine.h"
#include "LuminaEngine/input/Input.h"
#include "LuminaEngine/graphics/TextureManager.h"
#include <SDL3/SDL.h>

#ifdef LUA_AVAILABLE
#include "LuminaEngine/scripting/ScriptEngine.h"
#endif

#ifdef BOX2D_AVAILABLE
#include <box2d/box2d.h>
#endif

#include "LuminaEngine/utils/Logger.h"

namespace Lumina {

Engine::Engine()
    : m_isRunning(false)
    , m_isInitialized(false)
    , m_sdlInitialized(false)
    , m_width(1280)
    , m_height(720)
    , m_windowTitle("Lumina Engine")
    , m_window(nullptr)
    , m_renderer(nullptr)
    , m_lastFrameTime(0)
    , m_deltaTime(0.0f)
{
#ifdef BOX2D_AVAILABLE
    m_physicsWorld = nullptr;
#endif
#ifdef LUA_AVAILABLE
    m_scriptEngine = std::make_unique<ScriptEngine>();
#endif
}

Engine::~Engine() {
    Shutdown();
}

bool Engine::Initialize(const std::string& windowTitle, int width, int height) {
    if (m_isInitialized) {
        return true;
    }

    // Clean up any resources left by an earlier partial initialization.
    Shutdown();

    m_windowTitle = windowTitle;
    m_width = width;
    m_height = height;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        LUMINA_LOG_ERROR("Failed to initialize SDL: %s", SDL_GetError());
        return false;
    }
    m_sdlInitialized = true;

    m_window = SDL_CreateWindow(m_windowTitle.c_str(), m_width, m_height,
                                SDL_WINDOW_RESIZABLE);
    if (!m_window) {
        LUMINA_LOG_ERROR("Failed to create window: %s", SDL_GetError());
        Shutdown();
        return false;
    }

    // Lumina currently uses SDL3's renderer API as its single rendering backend.
    m_renderer = SDL_CreateRenderer(m_window, nullptr);
    if (!m_renderer) {
        LUMINA_LOG_ERROR("Failed to create renderer: %s", SDL_GetError());
        Shutdown();
        return false;
    }

    TextureManager::Init(m_renderer);

#ifdef BOX2D_AVAILABLE
    if (m_physicsWorld == nullptr) {
        m_physicsWorld = new b2World(b2Vec2(0.0f, -9.8f));
    }
#endif

#ifdef LUA_AVAILABLE
    if (!m_scriptEngine) {
        m_scriptEngine = std::make_unique<ScriptEngine>();
    }
    m_scriptEngine->Initialize(this);
#endif

    Input::Init();
    m_lastFrameTime = SDL_GetPerformanceCounter();
    m_isInitialized = true;
    m_isRunning = true;

    LUMINA_LOG_INFO("Engine initialized successfully.");
    return true;
}

void Engine::Run() {
    if (!m_isInitialized || !m_isRunning) {
        return;
    }

    LUMINA_LOG_INFO("Engine started running.");
    while (m_isRunning) {
        m_deltaTime = CalculateDeltaTime();

        // Snapshot previous input state before polling this frame's events.
        Input::Update();
        ProcessEvents();
        Update(m_deltaTime);
        Render();

        if (m_renderer) {
            SDL_RenderPresent(m_renderer);
        }
    }

    LUMINA_LOG_INFO("Engine stopped.");
}

void Engine::ProcessEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        Input::ProcessEvent(event);

        switch (event.type) {
            case SDL_EVENT_QUIT:
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                m_isRunning = false;
                break;
            case SDL_EVENT_KEY_DOWN:
                if (event.key.key == SDLK_ESCAPE && !event.key.repeat) {
                    m_isRunning = false;
                }
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                SDL_GetWindowSize(m_window, &m_width, &m_height);
                break;
            default:
                break;
        }
    }
}

void Engine::Update(float deltaTime) {
#ifdef BOX2D_AVAILABLE
    if (m_physicsWorld) {
        auto* world = static_cast<b2World*>(m_physicsWorld);
        world->Step(deltaTime, 6, 2);
    }
#endif

#ifdef LUA_AVAILABLE
    if (m_scriptEngine) {
        m_scriptEngine->Update(deltaTime);
    }
#endif
}

void Engine::Render() {
    if (!m_renderer) {
        return;
    }

    SDL_SetRenderDrawColor(m_renderer, 20, 20, 30, 255);
    SDL_RenderClear(m_renderer);

    const float rectX = static_cast<float>(m_width) / 2.0f - 50.0f;
    const float rectY = static_cast<float>(m_height) / 2.0f - 50.0f;
    const SDL_FRect rect = {rectX, rectY, 100.0f, 100.0f};
    SDL_SetRenderDrawColor(m_renderer, 100, 150, 255, 255);
    SDL_RenderFillRect(m_renderer, &rect);

#ifdef LUA_AVAILABLE
    if (m_scriptEngine) {
        m_scriptEngine->Render();
    }
#endif
}

float Engine::CalculateDeltaTime() {
    const uint64_t currentTime = SDL_GetPerformanceCounter();
    const uint64_t frequency = SDL_GetPerformanceFrequency();
    if (frequency == 0) {
        m_lastFrameTime = currentTime;
        return 0.0f;
    }

    float deltaTime = static_cast<float>(currentTime - m_lastFrameTime) /
                      static_cast<float>(frequency);
    m_lastFrameTime = currentTime;

    if (deltaTime > 0.1f) {
        deltaTime = 0.1f;
    }
    return deltaTime;
}

void Engine::Shutdown() {
    // Shutdown is deliberately independent from m_isRunning: the run loop
    // sets that flag to false before normal destruction.
    m_isRunning = false;

#ifdef LUA_AVAILABLE
    if (m_scriptEngine) {
        m_scriptEngine->Shutdown();
    }
#endif

#ifdef BOX2D_AVAILABLE
    if (m_physicsWorld) {
        delete static_cast<b2World*>(m_physicsWorld);
        m_physicsWorld = nullptr;
    }
#endif

    if (m_renderer) {
        TextureManager::Shutdown();
        SDL_DestroyRenderer(m_renderer);
        m_renderer = nullptr;
    }

    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }

    if (m_sdlInitialized) {
        SDL_Quit();
        m_sdlInitialized = false;
    }

    m_isInitialized = false;
}

#ifdef LUA_AVAILABLE
bool Engine::LoadScript(const std::string& filename) {
    return m_isInitialized && m_scriptEngine &&
           m_scriptEngine->IsInitialized() &&
           m_scriptEngine->LoadScript(filename);
}
#endif

} // namespace Lumina
