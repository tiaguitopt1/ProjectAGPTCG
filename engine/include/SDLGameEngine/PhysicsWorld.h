#pragma once

#include <cstdint>
#include <memory>
#include <vector>

namespace SDLGameEngine {

    // Identifies a physics body managed by PhysicsWorld.
    struct PhysicsBodyId {
        std::uint64_t value = 0;

        explicit operator bool() const noexcept {
            return value != 0;
        }
    };


    // Represents two bodies that started overlapping.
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


        // Create a rectangular sensor.
        // Position represents the centre of the rectangle.
        // All measurements are in pixels.
        PhysicsBodyId createBox(
            float centerX,
            float centerY,
            float width,
            float height
        );


        // Update the position of an existing body.
        void setPosition(
            PhysicsBodyId body,
            float centerX,
            float centerY
        );


        // Destroy a body and its associated shape.
        void destroyBody(PhysicsBodyId body);


        // Advance the physics simulation using a fixed time step.
        void step(float deltaTime);


        // Retrieve and clear the collisions detected since the last call.
        std::vector<PhysicsCollision> consumeCollisionEvents();


    private:

        class Impl;

        std::unique_ptr<Impl> m_impl;
    };

} // namespace SDLGameEngine