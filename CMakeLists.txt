cmake_minimum_required(VERSION 3.14)
project(LuminaEngine VERSION 1.0.0 DESCRIPTION "Lumina Engine - C++ game engine with SDL3, Box2D, and Lua/sol2" HOMEPAGE_URL "https://github.com/matias652/lumina-engine" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(LUMINA_BUILD_SHARED_LIBS "Build LuminaEngine as a shared library" OFF)
option(LUMINA_BUILD_EXAMPLES "Build example applications" ON)
option(LUMINA_BUILD_TESTS "Build tests (not yet implemented)" OFF)
option(LUMINA_USE_SYSTEM_SDL3 "Use system installed SDL3" ON)
option(LUMINA_USE_SYSTEM_LUA "Use system installed Lua" ON)
option(LUMINA_USE_SYSTEM_BOX2D "Use system installed Box2D" ON)
option(LUMINA_USE_SYSTEM_SOL2 "Use system installed sol2" OFF)

include(FetchContent)

if(LUMINA_USE_SYSTEM_SDL3)
    find_package(SDL3 CONFIG QUIET)
endif()
if(NOT TARGET SDL3::SDL3)
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(SDL3 QUIET IMPORTED_TARGET sdl3)
    endif()
endif()
if(NOT TARGET SDL3::SDL3 AND NOT TARGET PkgConfig::SDL3)
    message(STATUS "SDL3 not found; fetching pinned SDL3 preview-3.1.3")
    set(SDL_STATIC OFF CACHE BOOL "" FORCE)
    set(SDL_SHARED ON CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_DISABLE_INSTALL_DOCS ON CACHE BOOL "" FORCE)
    FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG preview-3.1.3 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(SDL3)
endif()

if(LUMINA_USE_SYSTEM_LUA)
    find_package(Lua 5.4 QUIET)
endif()
if(NOT LUA_FOUND)
    message(STATUS "Lua not found; fetching Lua 5.4.6")
    FetchContent_Declare(lua_src GIT_REPOSITORY https://github.com/lua/lua.git GIT_TAG v5.4.6 GIT_SHALLOW TRUE)
    FetchContent_GetProperties(lua_src)
    if(NOT lua_src_POPULATED)
        FetchContent_Populate(lua_src)
    endif()
    file(GLOB LUA_SOURCES CONFIGURE_DEPENDS "${lua_src_SOURCE_DIR}/*.c")
    list(REMOVE_ITEM LUA_SOURCES "${lua_src_SOURCE_DIR}/lua.c" "${lua_src_SOURCE_DIR}/luac.c")
    add_library(lua_static STATIC ${LUA_SOURCES})
    target_include_directories(lua_static PUBLIC $<BUILD_INTERFACE:${lua_src_SOURCE_DIR}> $<INSTALL_INTERFACE:include/lua>)
    if(UNIX)
        target_compile_definitions(lua_static PUBLIC LUA_USE_POSIX)
        target_link_libraries(lua_static PUBLIC ${CMAKE_DL_LIBS} m)
    endif()
    set(LUA_LIBRARIES lua_static)
    set(LUA_INCLUDE_DIR "${lua_src_SOURCE_DIR}")
    set(LUA_FOUND TRUE)
    set(LUA_FETCHED TRUE)
endif()

if(LUMINA_USE_SYSTEM_BOX2D)
    find_package(box2d CONFIG QUIET)
    if(NOT TARGET box2d::box2d AND NOT TARGET box2d)
        find_path(BOX2D_INCLUDE_DIR box2d/box2d.h)
        find_library(BOX2D_LIBRARY NAMES box2d)
    endif()
endif()
if(NOT TARGET box2d::box2d AND NOT TARGET box2d AND NOT (BOX2D_INCLUDE_DIR AND BOX2D_LIBRARY))
    message(STATUS "Box2D not found; fetching Box2D 2.4.1")
    set(BOX2D_BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)
    set(BOX2D_BUILD_TESTBED OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(box2d GIT_REPOSITORY https://github.com/erincatto/box2d.git GIT_TAG v2.4.1 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(box2d)
endif()
set(BOX2D_AVAILABLE FALSE)
set(LUMINA_NEEDS_BOX2D_CONFIG FALSE)
if(TARGET box2d AND NOT TARGET box2d::box2d)
    add_library(box2d::box2d ALIAS box2d)
endif()
if(TARGET box2d::box2d OR (BOX2D_INCLUDE_DIR AND BOX2D_LIBRARY))
    set(BOX2D_AVAILABLE TRUE)
endif()
if(TARGET box2d::box2d)
    set(LUMINA_NEEDS_BOX2D_CONFIG TRUE)
endif()

if(LUMINA_USE_SYSTEM_SOL2)
    find_path(SOL2_INCLUDE_DIR sol/sol.hpp)
    if(NOT SOL2_INCLUDE_DIR)
        message(FATAL_ERROR "LUMINA_USE_SYSTEM_SOL2 is ON but sol/sol.hpp was not found")
    endif()
else()
    FetchContent_Declare(sol2 GIT_REPOSITORY https://github.com/ThePhD/sol2.git GIT_TAG v3.3.0 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(sol2)
    set(SOL2_INCLUDE_DIR "${sol2_SOURCE_DIR}/include")
endif()

set(FRAMEWORK_SOURCES
    src/core/Engine.cpp
    src/utils/Logger.cpp
    src/input/Input.cpp
    src/graphics/TextureManager.cpp
    src/graphics/Sprite.cpp
    src/audio/Audio.cpp
)
if(LUA_FOUND)
    list(APPEND FRAMEWORK_SOURCES src/scripting/ScriptEngine.cpp)
endif()
if(BOX2D_AVAILABLE)
    list(APPEND FRAMEWORK_SOURCES src/physics/Physics.cpp)
endif()

if(LUMINA_BUILD_SHARED_LIBS)
    add_library(LuminaEngine SHARED ${FRAMEWORK_SOURCES})
else()
    add_library(LuminaEngine STATIC ${FRAMEWORK_SOURCES})
endif()
add_library(LuminaEngine::LuminaEngine ALIAS LuminaEngine)

target_include_directories(LuminaEngine PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
set(LUMINA_NEEDS_SDL3_CONFIG FALSE)
if(TARGET SDL3::SDL3)
    set(LUMINA_NEEDS_SDL3_CONFIG TRUE)
    target_link_libraries(LuminaEngine PUBLIC SDL3::SDL3)
elseif(TARGET PkgConfig::SDL3)
    # Export plain system library names instead of leaking a build-tree
    # pkg-config imported target into the installed package interface.
    target_include_directories(LuminaEngine SYSTEM PUBLIC $<BUILD_INTERFACE:${SDL3_INCLUDE_DIRS}>)
    target_link_libraries(LuminaEngine PUBLIC ${SDL3_LINK_LIBRARIES})
    target_compile_options(LuminaEngine PUBLIC ${SDL3_CFLAGS_OTHER})
else()
    target_link_libraries(LuminaEngine PUBLIC SDL3::SDL3)
endif()

if(SOL2_INCLUDE_DIR)
    target_include_directories(LuminaEngine PRIVATE "${SOL2_INCLUDE_DIR}")
endif()
if(LUA_FOUND)
    target_include_directories(LuminaEngine PRIVATE ${LUA_INCLUDE_DIR})
    target_link_libraries(LuminaEngine PUBLIC ${LUA_LIBRARIES})
    target_compile_definitions(LuminaEngine PUBLIC LUA_AVAILABLE)
endif()
if(BOX2D_AVAILABLE)
    if(TARGET box2d::box2d)
        target_link_libraries(LuminaEngine PRIVATE
            $<BUILD_INTERFACE:box2d::box2d>
            $<INSTALL_INTERFACE:box2d::box2d>)
    else()
        target_include_directories(LuminaEngine PRIVATE ${BOX2D_INCLUDE_DIR})
        target_link_libraries(LuminaEngine PRIVATE
            $<BUILD_INTERFACE:${BOX2D_LIBRARY}>
            $<INSTALL_INTERFACE:box2d>)
    endif()
    target_compile_definitions(LuminaEngine PRIVATE BOX2D_AVAILABLE)
endif()

target_compile_definitions(LuminaEngine PUBLIC LUMINA_LOGGING_ENABLED)
if(MSVC)
    target_compile_options(LuminaEngine PRIVATE /W4)
else()
    target_compile_options(LuminaEngine PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_target_properties(LuminaEngine PROPERTIES VERSION ${PROJECT_VERSION} SOVERSION ${PROJECT_VERSION_MAJOR})
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

if(LUA_FETCHED)
    install(TARGETS lua_static EXPORT LuminaEngineTargets ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
    install(DIRECTORY "${lua_src_SOURCE_DIR}/" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/lua FILES_MATCHING PATTERN "*.h")
endif()

install(TARGETS LuminaEngine EXPORT LuminaEngineTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY include/LuminaEngine DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} FILES_MATCHING PATTERN "*.h")
install(EXPORT LuminaEngineTargets FILE LuminaEngineTargets.cmake NAMESPACE LuminaEngine:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LuminaEngine)

configure_package_config_file(cmake/LuminaEngineConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/LuminaEngineConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LuminaEngine
)
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/LuminaEngineConfigVersion.cmake"
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion
)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/LuminaEngineConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/LuminaEngineConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LuminaEngine
)

if(UNIX AND NOT APPLE)
    install(FILES flatpak/org.luminaengine.LuminaEngine.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications OPTIONAL)
    install(FILES flatpak/org.luminaengine.LuminaEngine.metainfo.xml DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo OPTIONAL)
    install(FILES assets/logo.svg DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps RENAME org.luminaengine.LuminaEngine.svg OPTIONAL)
    install(DIRECTORY scripts DESTINATION ${CMAKE_INSTALL_DATADIR}/lumina-engine)
endif()

if(LUMINA_BUILD_EXAMPLES)
    add_executable(LuminaEngineExample examples/sandbox/main.cpp)
    target_link_libraries(LuminaEngineExample PRIVATE LuminaEngine)
    set_target_properties(LuminaEngineExample PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
    install(TARGETS LuminaEngineExample RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

if(LUMINA_BUILD_TESTS)
    message(WARNING "LUMINA_BUILD_TESTS is reserved; no automated test suite is currently defined.")
endif()

message(STATUS "Lumina Engine ${PROJECT_VERSION}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Lua scripting: ${LUA_FOUND}")
message(STATUS "Box2D physics: ${BOX2D_AVAILABLE}")
