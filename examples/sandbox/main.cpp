#include "LuminaEngine/LuminaEngine.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    Lumina::Engine engine;

    if (!engine.Initialize("Lumina Engine", 1280, 720)) {
        std::cerr << "Error: Could not initialize the engine" << std::endl;
        return 1;
    }

#ifdef LUA_AVAILABLE
    if (argc > 1 && argv[1] && argv[1][0] != '\0') {
        if (!engine.LoadScript(argv[1])) {
            std::cerr << "Error: Could not load Lua script: " << argv[1] << std::endl;
            engine.Shutdown();
            return 2;
        }
    }
#else
    if (argc > 1) {
        std::cerr << "Error: this build does not include Lua scripting support" << std::endl;
        engine.Shutdown();
        return 2;
    }
#endif

    engine.Run();
    engine.Shutdown();
    return 0;
}
