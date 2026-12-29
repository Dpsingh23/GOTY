#include "renderer.h"
#include "config.h"
#include "raymath.h"
#include "rlgl.h"
#include <cmath>

namespace {

// The six sides of what the camera can see. Anything fully outside isn't drawn.
// 📺 The area the camera can see 👇
struct Frustum {
    Vector4 plane[6];

    Frustum()   // reads the matrices BeginMode3D just set up
    {
        const Matrix m = MatrixMultiply(rlGetMatrixModelview(), rlGetMatrixProjection());
        const Vector4 axis[3] = {{m.m0, m.m4, m.m8, m.m12}, {m.m1, m.m5, m.m9, m.m13}, {m.m2, m.m6, m.m10, m.m14}};
        const Vector4 w = {m.m3, m.m7, m.m11, m.m15};

        for (int i = 0; i < 6; i++) {
            const Vector4 a = axis[i / 2];
            const float s = (i % 2) ? -1.0f : 1.0f;
            const Vector4 p = {w.x + s * a.x, w.y + s * a.y, w.z + s * a.z, w.w + s * a.w};
            const float length = sqrtf(p.x * p.x + p.y * p.y + p.z * p.z);
            plane[i] = {p.x / length, p.y / length, p.z / length, p.w / length};
        }
    }

    // 👁️ Is this sphere on screen? 👇
    bool sees(Vector3 c, float radius) const
    {
        for (const Vector4 &p : plane)
            if (p.x * c.x + p.y * c.y + p.z * c.z + p.w < -radius) return false;
        return true;
    }
};

// 🖼️ Draws every visible object in one group 👇
void drawList(const World &world, Surface surface, const Frustum &view)
{
    for (const Entity &e : world.entities(surface)) {
        if (!view.sees(e.center, e.radius)) continue;  // 👉 🙈 skip what you can't see
        const Model &model = world.model(e.model);
        for (int i = 0; i < model.meshCount; i++)
            if (e.mesh < 0 || e.mesh == i)
                DrawMesh(model.meshes[i], model.materials[model.meshMaterial[i]], e.transform);
    }
}

// 📨 Sends one value to a shader 👇
void setOnce(Shader shader, const char *name, const void *value, int type)
{
    SetShaderValue(shader, GetShaderLocation(shader, name), value, type);
}

} // namespace

// 📦 Loads shaders and sends fixed settings 👇
void Renderer::load()
{
    lit = LoadShader("assets/shaders/lit.vs", "assets/shaders/lit_fog.fs");
    fade = LoadShader("assets/shaders/lit.vs", "assets/shaders/fade.fs");

    litCameraPos = GetShaderLocation(lit, "cameraPos");
    litLightPos = GetShaderLocation(lit, "lightPos");
    litLightDir = GetShaderLocation(lit, "lightDir");
    litLightOn = GetShaderLocation(lit, "flashlightOn");
    fadeCameraPos = GetShaderLocation(fade, "cameraPos");

    // These never change, so they're sent once
    const float cone = cosf(DEG2RAD * cfg::CONE_DEGREES);
    const float fogStart = cfg::FOG_ENABLED ? cfg::FOG_START : 1e8f;   // off = fog very far away
    const float fogEnd = cfg::FOG_ENABLED ? cfg::FOG_END : 2e8f;
    setOnce(lit, "coneAngle", &cone, SHADER_UNIFORM_FLOAT);
    setOnce(lit, "lightRange", &cfg::LIGHT_RANGE, SHADER_UNIFORM_FLOAT);
    setOnce(lit, "fogStart", &fogStart, SHADER_UNIFORM_FLOAT);
    setOnce(lit, "fogEnd", &fogEnd, SHADER_UNIFORM_FLOAT);
    setOnce(lit, "fogColor", &cfg::FOG_COLOR, SHADER_UNIFORM_VEC3);
    setOnce(fade, "fogColor", &cfg::FOG_COLOR, SHADER_UNIFORM_VEC3);
}

// 🧹 Frees shaders 👇
void Renderer::unload()
{
    UnloadShader(lit);
    UnloadShader(fade);
}

// 🎨 Gives a model its shader 👇
void Renderer::apply(Model &model, Surface surface) const
{
    for (int i = 0; i < model.materialCount; i++)
        model.materials[i].shader = (surface == Surface::Fade) ? fade : lit;
}

// 🎬 Draws one frame of the 3D world 👇
void Renderer::draw(const World &world, const Camera3D &camera, const Flashlight &light) const
{
    const int lightOn = light.on;
    SetShaderValue(lit, litCameraPos, &camera.position, SHADER_UNIFORM_VEC3);
    SetShaderValue(lit, litLightPos, &light.position, SHADER_UNIFORM_VEC3);
    SetShaderValue(lit, litLightDir, &light.direction, SHADER_UNIFORM_VEC3);
    SetShaderValue(lit, litLightOn, &lightOn, SHADER_UNIFORM_INT);
    SetShaderValue(fade, fadeCameraPos, &camera.position, SHADER_UNIFORM_VEC3);

    BeginMode3D(camera);
    const Frustum view;  // 👉 📺 what's visible now

    rlEnableBackfaceCulling();
    drawList(world, Surface::Solid, view);
    rlDisableBackfaceCulling();
    drawList(world, Surface::TwoSided, view);
    rlEnableBackfaceCulling();
    drawList(world, Surface::Fade, view);

    EndMode3D();
}
