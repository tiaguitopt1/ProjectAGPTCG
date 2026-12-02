#include "SDLGameEngine/PhysicsWorld.h"

#include <box2d/box2d.h>

#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

namespace SDLGameEngine {

    namespace {

        // Box2D uses metres, while the game uses pixels.
        constexpr float pixelsPerMeter = 100.0f;

        // The physics simulation always runs at 60 updates per second.
        constexpr float fixedTimeStep = 1.0f / 60.0f;
        constexpr int subStepCount = 4;

        float toMeters(float pixels) {
            return pixels / pixelsPerMeter;
        }

    }


    class PhysicsWorld::Impl {
    public:

        struct BodyRecord {

            PhysicsBodyId id;
            b2BodyId bodyId{};

            BodyRecord(
                b2WorldId worldId,
                PhysicsBodyId bodyIdentifier,
                float centerX,
                float centerY,
                float width,
                float height
            )
                : id(bodyIdentifier)
            {
                b2BodyDef bodyDefinition =
                    b2DefaultBodyDef();

                bodyDefinition.type = b2_dynamicBody;

                bodyDefinition.position = {
                    toMeters(centerX),
                    toMeters(centerY)
                };

                bodyDefinition.enableSleep = false;

                bodyId = b2CreateBody(
                    worldId,
                    &bodyDefinition
                );

                if (!b2Body_IsValid(bodyId)) {
                    bodyId = {};

                    throw std::runtime_error(
                        "Failed to create Box2D body."
                    );
                }

                b2ShapeDef shapeDefinition =
                    b2DefaultShapeDef();

                shapeDefinition.isSensor = true;

                // Both shapes need sensor events to detect an overlap.
                shapeDefinition.enableSensorEvents = true;

                // Box2D uses this pointer to identify the body during collisions.
                shapeDefinition.userData = this;

                // Box2D uses half-width and half-height for rectangular shapes.
                const b2Polygon box = b2MakeBox(
                    toMeters(width * 0.5f),
                    toMeters(height * 0.5f)
                );

                const b2ShapeId shapeId =
                    b2CreatePolygonShape(
                        bodyId,
                        &shapeDefinition,
                        &box
                    );

                if (!b2Shape_IsValid(shapeId)) {

                    // Remove the body if its sensor shape could not be created.
                    b2DestroyBody(bodyId);

                    bodyId = {};

                    throw std::runtime_error(
                        "Failed to create Box2D sensor shape."
                    );
                }
            }


            // Destroying a body also destroys all shapes attached to it.
            ~BodyRecord() noexcept {

                if (b2Body_IsValid(bodyId)) {

                    b2DestroyBody(bodyId);

                    bodyId = {};
                }
            }


            // Box2D stores this object's address in userData, so it must not move.
            BodyRecord(const BodyRecord&) = delete;
            BodyRecord& operator=(const BodyRecord&) = delete;

            BodyRecord(BodyRecord&&) = delete;
            BodyRecord& operator=(BodyRecord&&) = delete;
        };


        Impl() {

            b2WorldDef worldDefinition =
                b2DefaultWorldDef();

            // The game uses manually controlled movement, so it needs no gravity.
            worldDefinition.gravity = { 0.0f, 0.0f };

            worldDefinition.enableSleep = false;

            m_worldId = b2CreateWorld(
                &worldDefinition
            );

            if (!b2World_IsValid(m_worldId)) {

                throw std::runtime_error(
                    "Failed to create Box2D physics world."
                );
            }
        }


        ~Impl() {

            // Destroy owned bodies before destroying the Box2D world.
            m_bodies.clear();

            m_collisionEvents.clear();

            if (b2World_IsValid(m_worldId)) {

                b2DestroyWorld(m_worldId);

                m_worldId = {};
            }
        }


        PhysicsBodyId createBox(
            float centerX,
            float centerY,
            float width,
            float height
        ) {

            if (width <= 0.0f || height <= 0.0f) {

                throw std::invalid_argument(
                    "Physics box dimensions must be positive."
                );
            }

            if (m_nextBodyId == 0) {

                throw std::overflow_error(
                    "Physics body identifier limit reached."
                );
            }

            const PhysicsBodyId newId{
                m_nextBodyId++
            };

            auto record = std::make_unique<BodyRecord>(
                m_worldId,
                newId,
                centerX,
                centerY,
                width,
                height
            );

            // unique_ptr keeps the BodyRecord at a stable address in the map.
            const auto result = m_bodies.emplace(
                newId.value,
                std::move(record)
            );

            if (!result.second) {

                throw std::runtime_error(
                    "Duplicate physics body identifier."
                );
            }

            return newId;
        }


        void setPosition(
            PhysicsBodyId body,
            float centerX,
            float centerY
        ) {

            const auto iterator =
                m_bodies.find(body.value);

            if (iterator == m_bodies.end()) {

                throw std::invalid_argument(
                    "Invalid physics body identifier."
                );
            }

            b2Body_SetTransform(
                iterator->second->bodyId,
                {
                    toMeters(centerX),
                    toMeters(centerY)
                },
                b2MakeRot(0.0f)
            );
        }


        void destroyBody(PhysicsBodyId body) {

            if (!body) {
                return;
            }

            const auto iterator =
                m_bodies.find(body.value);

            if (iterator == m_bodies.end()) {
                return;
            }

            // Erasing the unique_ptr calls BodyRecord's destructor.
            m_bodies.erase(iterator);
        }


        void step(float deltaTime) {

            if (deltaTime <= 0.0f) {
                return;
            }

            m_accumulator += deltaTime;

            // Fixed updates keep physics independent of the rendering frame rate.
            while (m_accumulator >= fixedTimeStep) {

                b2World_Step(
                    m_worldId,
                    fixedTimeStep,
                    subStepCount
                );

                collectSensorEvents();

                m_accumulator -= fixedTimeStep;
            }
        }


        void collectSensorEvents() {

            const b2SensorEvents sensorEvents =
                b2World_GetSensorEvents(m_worldId);

            for (int i = 0; i < sensorEvents.beginCount; ++i) {

                const b2SensorBeginTouchEvent& event =
                    sensorEvents.beginEvents[i];

                if (!b2Shape_IsValid(event.sensorShapeId) ||
                    !b2Shape_IsValid(event.visitorShapeId)) {

                    continue;
                }

                // Retrieve the BodyRecords stored in the shapes' userData.
                const auto* bodyA =
                    static_cast<const BodyRecord*>(
                        b2Shape_GetUserData(
                            event.sensorShapeId
                        )
                        );

                const auto* bodyB =
                    static_cast<const BodyRecord*>(
                        b2Shape_GetUserData(
                            event.visitorShapeId
                        )
                        );

                if (bodyA == nullptr || bodyB == nullptr) {
                    continue;
                }

                if (bodyA->id.value == bodyB->id.value) {
                    continue;
                }

                // Keep collision pairs in a consistent order.
                PhysicsCollision collision;

                if (bodyA->id.value < bodyB->id.value) {

                    collision = {
                        bodyA->id,
                        bodyB->id
                    };
                }
                else {

                    collision = {
                        bodyB->id,
                        bodyA->id
                    };
                }

                // Both shapes are sensors, so the same overlap can be reported twice.
                const auto existing = std::find_if(
                    m_collisionEvents.begin(),
                    m_collisionEvents.end(),
                    [&collision](const PhysicsCollision& current) {

                        return current.bodyA.value ==
                            collision.bodyA.value &&
                            current.bodyB.value ==
                            collision.bodyB.value;
                    }
                );

                if (existing == m_collisionEvents.end()) {
                    m_collisionEvents.push_back(collision);
                }
            }
        }


        std::vector<PhysicsCollision> consumeCollisionEvents() {

            std::vector<PhysicsCollision> events;

            events.swap(m_collisionEvents);

            return events;
        }


    private:

        b2WorldId m_worldId{};

        float m_accumulator = 0.0f;

        std::uint64_t m_nextBodyId = 1;

        std::unordered_map<
            std::uint64_t,
            std::unique_ptr<BodyRecord>
        > m_bodies;

        std::vector<PhysicsCollision> m_collisionEvents;
    };


    PhysicsWorld::PhysicsWorld()
        : m_impl(std::make_unique<Impl>())
    {
    }


    PhysicsWorld::~PhysicsWorld() = default;


    PhysicsBodyId PhysicsWorld::createBox(
        float centerX,
        float centerY,
        float width,
        float height
    ) {

        return m_impl->createBox(
            centerX,
            centerY,
            width,
            height
        );
    }


    void PhysicsWorld::setPosition(
        PhysicsBodyId body,
        float centerX,
        float centerY
    ) {

        m_impl->setPosition(
            body,
            centerX,
            centerY
        );
    }


    void PhysicsWorld::destroyBody(PhysicsBodyId body) {

        m_impl->destroyBody(body);
    }


    void PhysicsWorld::step(float deltaTime) {

        m_impl->step(deltaTime);
    }


    std::vector<PhysicsCollision>
        PhysicsWorld::consumeCollisionEvents() {

        return m_impl->consumeCollisionEvents();
    }

}