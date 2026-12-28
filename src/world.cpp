#include "world.h"
#include "raymath.h"
#include "renderer.h"
#include <cfloat>

int World::loadModel(const char *path, const Renderer &renderer, Surface surface)
{
    for (size_t i = 0; i < models.size(); i++)
        if (models[i].path == path) return static_cast<int>(i);

    Model model = LoadModel(path);
    if (model.meshCount == 0) TraceLog(LOG_ERROR, "Could not load model: %s", path);
    renderer.apply(model, surface);

    BoundingBox bounds = {};
    for (int i = 0; i < model.meshCount; i++) {
        const BoundingBox box = GetMeshBoundingBox(model.meshes[i]);
        bounds.min = (i == 0) ? box.min : Vector3Min(bounds.min, box.min);
        bounds.max = (i == 0) ? box.max : Vector3Max(bounds.max, box.max);
    }

    models.push_back({path, model, bounds, surface});
    return static_cast<int>(models.size()) - 1;
}

void World::place(int id, Vector3 position, float yawDegrees, float scale, bool solid)
{
    const LoadedModel &loaded = models[id];

    // Scale, then rotate, then move (the same order raylib's DrawModelEx uses)
    Matrix transform = MatrixMultiply(MatrixScale(scale, scale, scale), MatrixRotateY(DEG2RAD * yawDegrees));
    transform = MatrixMultiply(transform, MatrixTranslate(position.x, position.y, position.z));
    transform = MatrixMultiply(loaded.model.transform, transform);

    const Vector3 middle = Vector3Scale(Vector3Add(loaded.bounds.min, loaded.bounds.max), 0.5f);
    const float radius = Vector3Distance(loaded.bounds.min, loaded.bounds.max) * 0.5f * scale;

    lists[static_cast<int>(loaded.surface)].push_back({id, transform, Vector3Transform(middle, transform), radius});

    if (solid)
        for (int i = 0; i < loaded.model.meshCount; i++) grid.add(loaded.model.meshes[i], transform);
}

void World::scatter(int id, const Scatter &rules)
{
    const auto random01 = [] { return GetRandomValue(0, 10000) / 10000.0f; };

    for (int i = 0; i < rules.count; i++) {
        const float x = (random01() * 2.0f - 1.0f) * rules.area;
        const float z = (random01() * 2.0f - 1.0f) * rules.area;
        if (Vector2Distance({x, z}, {rules.keepClear.x, rules.keepClear.z}) < rules.keepClearRadius) continue;

        float y;
        if (!grid.heightAt(x, z, FLT_MAX, y)) continue;   // no ground here

        const float scale = Lerp(rules.minScale, rules.maxScale, random01());
        place(id, {x, y, z}, random01() * 360.0f, scale);
    }
}

void World::unload()
{
    for (LoadedModel &loaded : models) UnloadModel(loaded.model);
    models.clear();
    for (auto &list : lists) list.clear();
    grid.clear();
}
