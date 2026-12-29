#pragma once
#include "player.h"
#include "raylib.h"
#include "world.h"

// Owns the shaders. Uniform locations are looked up once, not every frame.
// 🖌️ Owns the shaders and draws the world 👇
class Renderer {
public:
    void load();
    void unload();
    void apply(Model &model, Surface surface) const;
    void draw(const World &world, const Camera3D &camera, const Flashlight &light) const;

private:
    Shader lit = {}, fade = {};  // 👉 💡 normal and see-through shaders
    int litCameraPos = -1, litLightPos = -1, litLightDir = -1, litLightOn = -1, fadeCameraPos = -1;  // 👉 🔌 slots for sending values to the shaders
};
