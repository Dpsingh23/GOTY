// Every number you might want to tweak, in one place.
#pragma once
#include "raylib.h"

namespace cfg {

// Window
inline constexpr const char *TITLE = "GOTY";
inline constexpr int SCREEN_WIDTH = 1600;
inline constexpr int SCREEN_HEIGHT = 900;
inline constexpr int TARGET_FPS = 60;
inline constexpr bool FULLSCREEN = true;

// Terrain
inline constexpr float TERRAIN_SCALE = 0.6f;
inline constexpr float TERRAIN_YAW = 180.0f;

// Player
inline constexpr Vector3 SPAWN = {0.0f, 100.0f, 0.0f};  // you drop in from the sky
inline constexpr float PLAYER_HEIGHT = 1.8f;
inline constexpr float STEP_HEIGHT = 0.6f;               // tallest ledge you can walk up
inline constexpr float MOVE_SPEED = 4.0f;
inline constexpr float SPRINT_MULTIPLIER = 39.5f;        // VERY fast; try 2.0f for a normal run
inline constexpr float JUMP_FORCE = 4.5f;
inline constexpr float GRAVITY = -9.8f;
inline constexpr float MOUSE_SENSITIVITY = 0.0009f;
inline constexpr bool FLY_WITH_LOOK = false;             // true: W follows your view (look up = lift off)

// Stamina (0 to 1)
inline constexpr float STAMINA_DRAIN = 0.20f;
inline constexpr float STAMINA_REGEN = 0.10f;
inline constexpr float SPRINT_LOCK_AT = 0.25f;
inline constexpr float SPRINT_UNLOCK_AT = 0.75f;

// Flashlight (F)
inline constexpr float CONE_DEGREES = 20.0f;
inline constexpr float LIGHT_RANGE = 16.0f;

// Fog and sky
inline constexpr bool FOG_ENABLED = false;
inline constexpr float FOG_START = 3.0f;
inline constexpr float FOG_END = 10.0f;
inline constexpr Vector3 FOG_COLOR = {0.03f, 0.03f, 0.06f};
inline constexpr Color SKY_COLOR = {10, 10, 20, 255};

} // namespace cfg
