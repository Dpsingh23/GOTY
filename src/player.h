#pragma once
#include "raylib.h"

class CollisionGrid;

struct Flashlight {
    Vector3 position;
    Vector3 direction;
    bool on;
};

// First-person controller: look, walk, sprint, stamina, jump, gravity.
class Player {
public:
    void spawn(Vector3 at);
    void update(float dt, const CollisionGrid &ground);

    const Camera3D &camera() const { return cam; }
    Flashlight flashlight() const;

private:
    void applyGravity(float dt, const CollisionGrid &ground);
    void look(float dt);
    void updateStamina(float dt, bool wantsToSprint);
    void walk(Vector3 direction, float distance, const CollisionGrid &ground);

    Camera3D cam = {};
    Vector3 spawnPoint = {};
    Vector3 forward = {0.0f, 0.0f, 1.0f};
    Vector3 lightDir = {0.0f, 0.0f, 1.0f};
    float yaw = 0.0f, pitch = 0.0f, verticalVelocity = 0.0f, stamina = 1.0f;
    bool grounded = false, sprinting = false, sprintLocked = false, lightOn = true;
};
