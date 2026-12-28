#pragma once
#include "collision.h"
#include "raylib.h"
#include <string>
#include <vector>

class Renderer;

// How a model is drawn. Fade = see-through, drawn last.
enum class Surface { Solid, TwoSided, Fade };

struct Entity {
    int model;           // which loaded model
    Matrix transform;    // position, rotation and scale, worked out once
    Vector3 center;      // bounding sphere, used to skip off-screen things
    float radius;
};

// Rules for sprinkling copies of a model over the ground
struct Scatter {
    int count;
    float area;                  // x and z are picked in [-area, area]
    float minScale, maxScale;
    Vector3 keepClear;           // nothing spawns within keepClearRadius of this spot
    float keepClearRadius;
};

class World {
public:
    // Each file is loaded once; asking again returns the same model
    int loadModel(const char *path, const Renderer &renderer, Surface surface = Surface::Solid);
    void place(int model, Vector3 position, float yawDegrees, float scale, bool solid = false);
    void bakeCollision() { grid.build(); }           // after placing solid things
    void scatter(int model, const Scatter &rules);   // after bakeCollision()
    void unload();

    const CollisionGrid &ground() const { return grid; }
    const Model &model(int id) const { return models[id].model; }
    const std::vector<Entity> &entities(Surface surface) const { return lists[static_cast<int>(surface)]; }

private:
    struct LoadedModel {
        std::string path;
        Model model;
        BoundingBox bounds;
        Surface surface;
    };

    std::vector<LoadedModel> models;
    std::vector<Entity> lists[3];    // one per Surface, so drawing needs no sorting
    CollisionGrid grid;
};
