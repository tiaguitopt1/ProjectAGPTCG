#include "SDLGameEngine/PhysicsWorld.h"

#include <box2d/box2d.h>

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

namespace SDLGameEngine {

    namespace {

        // Convert screen pixels into Box2D metres.
        constexpr float pixelsPerMeter = 100.0f;

        // Physics simulation settings.
        constexpr float fixedTimeStep = 1.0f / 60.0f;
        constexpr int subStepCount = 4;


        float toMeters(float pixels) {
            return pixels / pixelsPerMeter;
        }

    }


    // ============================================================
    // INTERNAL IMPLEMENTATION
    // ============================================================

    class PhysicsWorld::Impl {
    public:

        struct BodyRecord {
            PhysicsBodyId id;
            b2BodyId bodyId{};
        };


        Impl() {

            // ----------------------------------------------------
            // Create Box2D world
            // ----------------------------------------------------

            b2WorldDef worldDefinition =
                b2DefaultWorldDef();

            // This game uses manually controlled movement.
            // No gravity is required.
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

            // Destroy the complete world.
            // Box2D also destroys its bodies and shapes.
            if (b2World_IsValid(m_worldId)) {
                b2DestroyWorld(m_worldId);
            }
        }


        // --------------------------------------------------------
        // CREATE BOX
        // --------------------------------------------------------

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

            // Create a stable record for this body.
            auto record = std::make_unique<BodyRecord>();

            record->id = newId;

            auto result = m_bodies.emplace(
                newId.value,
                std::move(record)
            );

            BodyRecord& storedRecord = *result.first->second;

            // ----------------------------------------------------
            // Create Box2D body
            // ----------------------------------------------------

            b2BodyDef bodyDefinition =
                b2DefaultBodyDef();

            bodyDefinition.type = b2_dynamicBody;

            bodyDefinition.position = {
                toMeters(centerX),
                toMeters(centerY)
            };

            bodyDefinition.enableSleep = false;

            storedRecord.bodyId = b2CreateBody(
                m_worldId,
                &bodyDefinition
            );

            if (!b2Body_IsValid(storedRecord.bodyId)) {

                m_bodies.erase(result.first);

                throw std::runtime_error(
                    "Failed to create Box2D body."
                );
            }

            // ----------------------------------------------------
            // Create sensor shape
            // ----------------------------------------------------

            b2ShapeDef shapeDefinition =
                b2DefaultShapeDef();

            shapeDefinition.isSensor = true;

            // Sensor events must be enabled for both
            // shapes involved in an overlap.
            shapeDefinition.enableSensorEvents = true;

            // Store a pointer to our stable body record.
            shapeDefinition.userData = &storedRecord;

            // Box2D uses half-width and half-height.
            const b2Polygon box = b2MakeBox(
                toMeters(width * 0.5f),
                toMeters(height * 0.5f)
            );

            const b2ShapeId shapeId =
                b2CreatePolygonShape(
                    storedRecord.bodyId,
                    &shapeDefinition,
                    &box
                );

            if (!b2Shape_IsValid(shapeId)) {

                b2DestroyBody(storedRecord.bodyId);

                m_bodies.erase(result.first);

                throw std::runtime_error(
                    "Failed to create Box2D sensor shape."
                );
            }

            return newId;
        }


        // --------------------------------------------------------
        // UPDATE BODY POSITION
        // --------------------------------------------------------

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


        // --------------------------------------------------------
        // DESTROY BODY
        // --------------------------------------------------------

        void destroyBody(PhysicsBodyId body) {

            if (!body) {
                return;
            }

            const auto iterator =
                m_bodies.find(body.value);

            if (iterator == m_bodies.end()) {
                return;
            }

            // Destroying the body also destroys its shape.
            b2DestroyBody(
                iterator->second->bodyId
            );

            m_bodies.erase(iterator);
        }


        // --------------------------------------------------------
        // FIXED STEP UPDATE
        // --------------------------------------------------------

        void step(float deltaTime) {

            if (deltaTime <= 0.0f) {
                return;
            }

            m_accumulator += deltaTime;

            // The simulation always advances in fixed intervals,
            // regardless of the rendering frame rate.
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


        // --------------------------------------------------------
        // COLLECT SENSOR EVENTS
        // --------------------------------------------------------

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

                // Retrieve our body records from Box2D.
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

                // Keep the identifiers in a consistent order.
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

                // Both shapes are sensors, so Box2D may report
                // the same overlap from both sensor directions.
                // Avoid storing duplicate collision pairs.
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


        // --------------------------------------------------------
        // CONSUME COLLISION EVENTS
        // --------------------------------------------------------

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


    // ============================================================
    // PUBLIC PHYSICS WORLD
    // ============================================================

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

} // namespace SDLGameEngine