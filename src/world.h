#pragma once
#include "collision.h"
#include "raylib.h"
#include <string>
#include <vector>

class Renderer;

// How a model is drawn. Fade = see-through, drawn last.
// 🎭 Solid, two-sided (leaves) or see-through 👇
enum class Surface { Solid, TwoSided, Fade };

// 📦 One placed object 👇
struct Entity {
    int model;  // 👉 🧩 which model
    int mesh;  // 👉 🔺 which mesh, -1 = all
    Matrix transform;  // 👉 📐 position, rotation, size
    Vector3 center;  // 👉 🎯 middle of its bounding sphere
    float radius;  // 👉 ⭕ size of that sphere
};

// Rules for sprinkling copies of a model over the ground
// 🌱 Rules for random placement 👇
struct Scatter {
    int count;  // 👉 🔢 number of tries
    float area;  // 👉 🗺️ half-width of the area
    float minScale, maxScale;  // 👉 📏 smallest and biggest size
    Vector3 keepClear;  // 👉 🚫 spot to keep empty
    float keepClearRadius;  // 👉 ⭕ how big that spot is
};

// 🌍 Holds all models and placed objects 👇
class World {
public:
    // Each file is loaded once; asking again returns the same model
    int loadModel(const char *path, const Renderer &renderer, Surface surface = Surface::Solid);  // 👉 📦 load once
    void place(int model, Vector3 position, float yawDegrees, float scale, bool solid = false);  // 👉 📍 put one copy down
    // Loads a Blender export; Alt+D copies share one mesh
    void placeCopies(const char *path, const Renderer &renderer, Surface surface, Matrix level, bool solid);  // 👉 🌲 load a Blender export
    void bakeCollision() { grid.build(); }  // 👉 🧱 build collision
    void scatter(int model, const Scatter &rules);  // 👉 🌱 sprinkle copies
    void unload();  // 👉 🧹 cleanup

    const CollisionGrid &ground() const { return grid; }  // 👉 🟫 collision grid
    const Model &model(int id) const { return models[id].model; }
    const std::vector<Entity> &entities(Surface surface) const { return lists[static_cast<int>(surface)]; }

private:
    struct LoadedModel {
        std::string path;
        Model model;
        BoundingBox bounds;
        Surface surface;
    };

    std::vector<LoadedModel> models;  // 👉 📚 loaded models
    std::vector<Entity> lists[3];  // 👉 🗂️ objects grouped by surface
    CollisionGrid grid;
};
