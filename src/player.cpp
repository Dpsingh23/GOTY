#include "player.h"
#include "collision.h"
#include "config.h"
#include "raymath.h"
#include <cfloat>
#include <cmath>

void Player::spawn(Vector3 at)
{
    spawnPoint = at;
    cam.position = at;
    cam.target = Vector3Add(at, forward);
    cam.up = {0.0f, 1.0f, 0.0f};
    cam.fovy = 70.0f;
    cam.projection = CAMERA_PERSPECTIVE;
    verticalVelocity = 0.0f;
    grounded = false;
}

void Player::update(float dt, const CollisionGrid &ground)
{
    applyGravity(dt, ground);

    if (IsKeyPressed(KEY_F)) lightOn = !lightOn;
    look(dt);

    const Vector3 ahead = cfg::FLY_WITH_LOOK ? forward : Vector3{sinf(yaw), 0.0f, cosf(yaw)};
    const Vector3 right = {-cosf(yaw), 0.0f, sinf(yaw)};

    Vector3 move = {0.0f, 0.0f, 0.0f};
    if (IsKeyDown(KEY_W)) move = Vector3Add(move, ahead);
    if (IsKeyDown(KEY_S)) move = Vector3Subtract(move, ahead);
    if (IsKeyDown(KEY_D)) move = Vector3Add(move, right);
    if (IsKeyDown(KEY_A)) move = Vector3Subtract(move, right);

    const bool moving = Vector3Length(move) > 0.1f;
    updateStamina(dt, moving && IsKeyDown(KEY_LEFT_SHIFT));

    if (IsKeyPressed(KEY_SPACE) && grounded) {
        verticalVelocity = cfg::JUMP_FORCE;
        grounded = false;
    }

    if (moving) {
        const float speed = cfg::MOVE_SPEED * (sprinting ? cfg::SPRINT_MULTIPLIER : 1.0f);
        walk(Vector3Normalize(move), speed * dt, ground);
    }
    cam.target = Vector3Add(cam.position, forward);
}

Flashlight Player::flashlight() const
{
    return {Vector3Add(cam.position, Vector3Scale(forward, 0.4f)), lightDir, lightOn};
}

void Player::applyGravity(float dt, const CollisionGrid &ground)
{
    const float previousY = cam.position.y;
    verticalVelocity += cfg::GRAVITY * dt;
    cam.position.y += verticalVelocity * dt;
    grounded = false;

    // Search from where we just were, so a fast fall can't pass through the floor
    float floorY;
    const float searchFrom = fmaxf(previousY, cam.position.y) + 1.0f;
    if (ground.heightAt(cam.position.x, cam.position.z, searchFrom, floorY)
        && cam.position.y <= floorY + cfg::PLAYER_HEIGHT) {
        cam.position.y = floorY + cfg::PLAYER_HEIGHT;
        verticalVelocity = 0.0f;
        grounded = true;
    }

    if (cam.position.y < ground.bottom() - 50.0f) spawn(spawnPoint);  // fell off the map
}

void Player::look(float dt)
{
    const Vector2 mouse = GetMouseDelta();
    yaw -= mouse.x * cfg::MOUSE_SENSITIVITY;
    pitch = Clamp(pitch - mouse.y * cfg::MOUSE_SENSITIVITY, -1.5f, 1.5f);
    forward = {cosf(pitch) * sinf(yaw), sinf(pitch), cosf(pitch) * cosf(yaw)};

    // The flashlight trails the view slightly (same feel at any frame rate)
    lightDir = Vector3Lerp(lightDir, forward, 1.0f - powf(0.85f, dt * 60.0f));
}

void Player::updateStamina(float dt, bool wantsToSprint)
{
    sprinting = wantsToSprint && !sprintLocked;
    const float change = sprinting ? -cfg::STAMINA_DRAIN : cfg::STAMINA_REGEN;
    stamina = Clamp(stamina + change * dt, 0.0f, 1.0f);

    if (stamina <= cfg::SPRINT_LOCK_AT) sprintLocked = true;
    if (stamina >= cfg::SPRINT_UNLOCK_AT) sprintLocked = false;
}

void Player::walk(Vector3 direction, float distance, const CollisionGrid &ground)
{
    // Short hops, so sprinting climbs slopes just like walking does
    const int hops = 1 + static_cast<int>(distance / 0.25f);
    const Vector3 hop = Vector3Scale(direction, distance / hops);

    for (int i = 0; i < hops; i++) {
        const Vector3 next = Vector3Add(cam.position, hop);
        float floorY;
        const bool hit = ground.heightAt(next.x, next.z, FLT_MAX, floorY);
        if (hit && floorY > cam.position.y - cfg::PLAYER_HEIGHT + cfg::STEP_HEIGHT) break;  // too tall to step onto

        cam.position = next;
        if (!hit) continue;

        // Step up, or stay glued to the ground when heading downhill
        const float gap = cam.position.y - cfg::PLAYER_HEIGHT - floorY;
        if (gap < 0.0f || (grounded && hop.y <= 0.0f && gap <= cfg::STEP_HEIGHT))
            cam.position.y = floorY + cfg::PLAYER_HEIGHT;
    }
}
