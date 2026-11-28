#pragma once

#include <memory>

namespace Lumina {

class PhysicsWorld {
public:
    PhysicsWorld();
    ~PhysicsWorld();

    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    void Init(float gravityX = 0.0f, float gravityY = -9.8f);
    void Shutdown();
    void Step(float deltaTime);
    void SetGravity(float x, float y);

    int CreateBody(float x, float y, bool isDynamic = true);
    void DestroyBody(int bodyId);
    void ApplyForce(int bodyId, float forceX, float forceY);
    void ApplyImpulse(int bodyId, float impulseX, float impulseY);
    void GetPosition(int bodyId, float* outX, float* outY);
    void SetPosition(int bodyId, float x, float y);
    void GetVelocity(int bodyId, float* outVx, float* outVy);
    void SetVelocity(int bodyId, float vx, float vy);

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace Lumina
