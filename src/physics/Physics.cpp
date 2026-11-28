#include "LuminaEngine/physics/Physics.h"
#include "LuminaEngine/utils/Logger.h"

#include <unordered_map>

#ifdef BOX2D_AVAILABLE
#include <box2d/box2d.h>
#endif

namespace Lumina {

struct PhysicsWorld::Impl {
#ifdef BOX2D_AVAILABLE
    std::unique_ptr<b2World> world;
    std::unordered_map<int, b2Body*> bodies;
    int nextBodyId = 1;
#endif
};

PhysicsWorld::PhysicsWorld() : m_impl(std::make_unique<Impl>()) {}
PhysicsWorld::~PhysicsWorld() { Shutdown(); }

void PhysicsWorld::Init(float gravityX, float gravityY) {
#ifdef BOX2D_AVAILABLE
    Shutdown();
    m_impl->world = std::make_unique<b2World>(b2Vec2(gravityX, gravityY));
    m_impl->nextBodyId = 1;
    LUMINA_LOG_INFO("PhysicsWorld initialized with gravity (%.2f, %.2f)", gravityX, gravityY);
#else
    (void)gravityX; (void)gravityY;
    LUMINA_LOG_WARNING("PhysicsWorld: Box2D support is not compiled in");
#endif
}

void PhysicsWorld::Shutdown() {
#ifdef BOX2D_AVAILABLE
    if (m_impl) {
        m_impl->bodies.clear();
        m_impl->world.reset();
        m_impl->nextBodyId = 1;
    }
#endif
}

void PhysicsWorld::Step(float deltaTime) {
#ifdef BOX2D_AVAILABLE
    if (m_impl->world && deltaTime > 0.0f) m_impl->world->Step(deltaTime, 6, 2);
#else
    (void)deltaTime;
#endif
}

void PhysicsWorld::SetGravity(float x, float y) {
#ifdef BOX2D_AVAILABLE
    if (m_impl->world) m_impl->world->SetGravity(b2Vec2(x, y));
#else
    (void)x; (void)y;
#endif
}

int PhysicsWorld::CreateBody(float x, float y, bool isDynamic) {
#ifdef BOX2D_AVAILABLE
    if (!m_impl->world) return -1;
    b2BodyDef definition;
    definition.type = isDynamic ? b2_dynamicBody : b2_staticBody;
    definition.position.Set(x, y);
    b2Body* body = m_impl->world->CreateBody(&definition);
    if (!body) return -1;
    const int id = m_impl->nextBodyId++;
    m_impl->bodies.emplace(id, body);
    return id;
#else
    (void)x; (void)y; (void)isDynamic;
    return -1;
#endif
}

void PhysicsWorld::DestroyBody(int bodyId) {
#ifdef BOX2D_AVAILABLE
    const auto it = m_impl->bodies.find(bodyId);
    if (m_impl->world && it != m_impl->bodies.end()) {
        m_impl->world->DestroyBody(it->second);
        m_impl->bodies.erase(it);
    }
#else
    (void)bodyId;
#endif
}

void PhysicsWorld::ApplyForce(int bodyId, float forceX, float forceY) {
#ifdef BOX2D_AVAILABLE
    const auto it = m_impl->bodies.find(bodyId);
    if (it != m_impl->bodies.end()) it->second->ApplyForceToCenter(b2Vec2(forceX, forceY), true);
#else
    (void)bodyId; (void)forceX; (void)forceY;
#endif
}

void PhysicsWorld::ApplyImpulse(int bodyId, float impulseX, float impulseY) {
#ifdef BOX2D_AVAILABLE
    const auto it = m_impl->bodies.find(bodyId);
    if (it != m_impl->bodies.end()) it->second->ApplyLinearImpulseToCenter(b2Vec2(impulseX, impulseY), true);
#else
    (void)bodyId; (void)impulseX; (void)impulseY;
#endif
}

void PhysicsWorld::GetPosition(int bodyId, float* outX, float* outY) {
#ifdef BOX2D_AVAILABLE
    const auto it = m_impl->bodies.find(bodyId);
    if (it != m_impl->bodies.end()) {
        const b2Vec2 p = it->second->GetPosition();
        if (outX) *outX = p.x;
        if (outY) *outY = p.y;
        return;
    }
#else
    (void)bodyId;
#endif
    if (outX) *outX = 0.0f;
    if (outY) *outY = 0.0f;
}

void PhysicsWorld::SetPosition(int bodyId, float x, float y) {
#ifdef BOX2D_AVAILABLE
    const auto it = m_impl->bodies.find(bodyId);
    if (it != m_impl->bodies.end()) it->second->SetTransform(b2Vec2(x, y), it->second->GetAngle());
#else
    (void)bodyId; (void)x; (void)y;
#endif
}

void PhysicsWorld::GetVelocity(int bodyId, float* outVx, float* outVy) {
#ifdef BOX2D_AVAILABLE
    const auto it = m_impl->bodies.find(bodyId);
    if (it != m_impl->bodies.end()) {
        const b2Vec2 v = it->second->GetLinearVelocity();
        if (outVx) *outVx = v.x;
        if (outVy) *outVy = v.y;
        return;
    }
#else
    (void)bodyId;
#endif
    if (outVx) *outVx = 0.0f;
    if (outVy) *outVy = 0.0f;
}

void PhysicsWorld::SetVelocity(int bodyId, float vx, float vy) {
#ifdef BOX2D_AVAILABLE
    const auto it = m_impl->bodies.find(bodyId);
    if (it != m_impl->bodies.end()) it->second->SetLinearVelocity(b2Vec2(vx, vy));
#else
    (void)bodyId; (void)vx; (void)vy;
#endif
}

} // namespace Lumina
