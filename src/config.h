// Every number you might want to tweak, in one place.
#pragma once
#include "raylib.h"

namespace cfg {

// Window
inline constexpr const char *TITLE = "GOTY";  // 👉 🏷️ window title
inline constexpr int SCREEN_WIDTH = 1600;  // 👉 ↔️ window width in pixels
inline constexpr int SCREEN_HEIGHT = 900;  // 👉 ↕️ window height in pixels
inline constexpr int TARGET_FPS = 60;  // 👉 ⏱️ max frames per second
inline constexpr bool FULLSCREEN = true;  // 👉 🖥️ start in fullscreen

// Terrain
inline constexpr float TERRAIN_SCALE = 0.6f;  // 👉 📏 size of terrain and level pieces
inline constexpr float TERRAIN_YAW = 180.0f;  // 👉 🧭 rotation of terrain and level (degrees)

// Player
inline constexpr Vector3 SPAWN = {0.0f, 100.0f, 0.0f};  // 👉 🪂 where you appear
inline constexpr float PLAYER_HEIGHT = 1.8f;  // 👉 🧍 eye height above the ground
inline constexpr float STEP_HEIGHT = 0.6f;  // 👉 🪜 tallest ledge you can walk up
inline constexpr float MOVE_SPEED = 4.0f;  // 👉 🚶 player's walking speed
inline constexpr float SPRINT_MULTIPLIER = 39.5f;  // 👉 🛸 sprint = walking speed times this
inline constexpr float JUMP_FORCE = 4.5f;  // 👉 🦘 upward speed when you jump
inline constexpr float GRAVITY = -9.8f;  // 👉 🍎 pulls you down
inline constexpr float MOUSE_SENSITIVITY = 0.0009f;  // 👉 🖱️ how fast the view turns
inline constexpr bool FLY_WITH_LOOK = false;  // 👉 🕊️ true = W follows your view, so you can fly

// Stamina (0 to 1)
inline constexpr float STAMINA_DRAIN = 0.20f;  // 👉 🥵 stamina lost per second sprinting
inline constexpr float STAMINA_REGEN = 0.10f;  // 👉 😮‍💨 stamina regained per second
inline constexpr float SPRINT_LOCK_AT = 0.25f;  // 👉 🔒 too tired to sprint below this
inline constexpr float SPRINT_UNLOCK_AT = 0.75f;  // 👉 🔓 can sprint again above this

// Flashlight (F)
inline constexpr float CONE_DEGREES = 20.0f;  // 👉 🔦 flashlight beam width
inline constexpr float LIGHT_RANGE = 16.0f;  // 👉 📡 how far the flashlight reaches

// Fog and sky
inline constexpr bool FOG_ENABLED = false;  // 👉 🌫️ fog on or off
inline constexpr float FOG_START = 3.0f;  // 👉 ▶️ distance where fog begins
inline constexpr float FOG_END = 10.0f;  // 👉 ⏹️ distance where fog is solid
inline constexpr Vector3 FOG_COLOR = {0.03f, 0.03f, 0.06f};  // 👉 🎨 fog colour
inline constexpr Color SKY_COLOR = {10, 10, 20, 255};  // 👉 🌌 night sky colour

} // namespace cfg
