#pragma once
#include "raylib.h"

class CollisionGrid;

// 🔦 What the renderer needs to know about your light 👇
struct Flashlight {
    Vector3 position;  // 👉 📍 where it is
    Vector3 direction;  // 👉 ➡️ where it points
    bool on;  // 👉 💡 switched on?
};

// First-person controller: look, walk, sprint, stamina, jump, gravity.
// 🧍 First-person controller 👇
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

    Camera3D cam = {};  // 👉 🎥 your eyes
    Vector3 spawnPoint = {};  // 👉 🪂 where you respawn
    Vector3 forward = {0.0f, 0.0f, 1.0f};  // 👉 👀 direction you look
    Vector3 lightDir = {0.0f, 0.0f, 1.0f};  // 👉 🔦 flashlight direction
    float yaw = 0.0f, pitch = 0.0f, verticalVelocity = 0.0f, stamina = 1.0f;  // 👉 🧭 yaw/pitch = look angles, verticalVelocity = fall or jump speed, stamina = 0 to 1
    bool grounded = false, sprinting = false, sprintLocked = false, lightOn = true;  // 👉 🚩 on ground, sprinting, too tired, light on
};
