#pragma once

#include <cstdint>
#include <memory>
#include <vector>

namespace SDLGameEngine {

    struct PhysicsBodyId {
        std::uint64_t value = 0;

        explicit operator bool() const noexcept {
            return value != 0;
        }
    };

    struct PhysicsCollision {
        PhysicsBodyId bodyA;
        PhysicsBodyId bodyB;
    };

    class PhysicsWorld final {
    public:
        PhysicsWorld();

        ~PhysicsWorld();

        PhysicsWorld(const PhysicsWorld&) = delete;
        PhysicsWorld& operator=(const PhysicsWorld&) = delete;

        PhysicsWorld(PhysicsWorld&&) = delete;
        PhysicsWorld& operator=(PhysicsWorld&&) = delete;

        // Position is the centre of the box. All measurements are in pixels.
        PhysicsBodyId createBox(
            float centerX,
            float centerY,
            float width,
            float height
        );

        void setPosition(
            PhysicsBodyId body,
            float centerX,
            float centerY
        );

        void destroyBody(PhysicsBodyId body);

        // Advance the simulation using a fixed time step.
        void step(float deltaTime);

        // Returns the collisions detected since the previous call and clears the events.
        std::vector<PhysicsCollision> consumeCollisionEvents();

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

}