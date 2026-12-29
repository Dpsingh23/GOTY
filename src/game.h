#pragma once
#include "player.h"
#include "renderer.h"
#include "world.h"

// Owns everything and decides what happens in each frame.
// 🎮 The boss object: owns everything 👇
class Game {
public:
    void load();  // 👉 📦 setup
    void update(float dt);  // 👉 🧠 logic each frame
    void draw() const;  // 👉 🎨 drawing each frame
    void unload();  // 👉 🧹 cleanup

private:
    Renderer renderer;  // 👉 🖌️ shaders and drawing
    World world;  // 👉 🌍 models and collision
    Player player;  // 👉 🧍 you
};
