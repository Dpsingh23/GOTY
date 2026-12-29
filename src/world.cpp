#include "world.h"
#include "raymath.h"
#include "renderer.h"
#include <cfloat>
#include <map>
#define CGLTF_IMPLEMENTATION
#include "cgltf.h"

// 📦 Loads a model file once and gives back its number 👇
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

// 📍 Places a whole model; solid = you can collide with it 👇
void World::place(int id, Vector3 position, float yawDegrees, float scale, bool solid)
{
    const LoadedModel &loaded = models[id];

    // Scale, then rotate, then move (the same order raylib's DrawModelEx uses)
    Matrix transform = MatrixMultiply(MatrixScale(scale, scale, scale), MatrixRotateY(DEG2RAD * yawDegrees));
    transform = MatrixMultiply(transform, MatrixTranslate(position.x, position.y, position.z));
    transform = MatrixMultiply(loaded.model.transform, transform);

    const Vector3 middle = Vector3Scale(Vector3Add(loaded.bounds.min, loaded.bounds.max), 0.5f);
    const float radius = Vector3Distance(loaded.bounds.min, loaded.bounds.max) * 0.5f * scale;  // 👉 ⭕ used to skip off-screen objects

    lists[static_cast<int>(loaded.surface)].push_back({id, -1, transform, Vector3Transform(middle, transform), radius});

    if (solid)
        for (int i = 0; i < loaded.model.meshCount; i++) grid.add(loaded.model.meshes[i], transform);
}

// 🌲 Loads a Blender export and shares meshes between Alt+D copies 👇
void World::placeCopies(const char *path, const Renderer &renderer, Surface surface, Matrix level, bool solid)
{
    const int id = loadModel(path, renderer, surface);
    Model &model = models[id].model;

    cgltf_options options = {};
    cgltf_data *data = nullptr;  // 👉 📖 reads the file's object list
    if (cgltf_parse_file(&options, path, &data) != cgltf_result_success) return;

    struct First { Matrix undo; int mesh; };
    std::map<const cgltf_primitive *, First> seen;  // 👉 🧠 meshes already seen
    int next = 0;  // 👉 🔢 current raylib mesh

    for (cgltf_size n = 0; n < data->nodes_count; n++) {
        const cgltf_node &node = data->nodes[n];
        if (!node.mesh) continue;

        float f[16];
        cgltf_node_transform_world(&node, f);
        const Matrix here = {f[0], f[4], f[8], f[12], f[1], f[5], f[9], f[13],  // 👉 📍 where Blender put this object
                             f[2], f[6], f[10], f[14], f[3], f[7], f[11], f[15]};

        for (cgltf_size p = 0; p < node.mesh->primitives_count; p++) {
            const cgltf_primitive *shape = &node.mesh->primitives[p];
            if (shape->type != cgltf_primitive_type_triangles || next >= model.meshCount) continue;

            Matrix transform = level;
            int mesh = next;
            const auto found = seen.find(shape);
            if (found == seen.end()) {
                seen[shape] = {MatrixInvert(here), next};
            } else {
                // A linked copy: reuse the first mesh, moved to this spot
                mesh = found->second.mesh;
                transform = MatrixMultiply(MatrixMultiply(found->second.undo, here), level);
                UnloadMesh(model.meshes[next]);  // 👉 ♻️ throw away the duplicate
                model.meshes[next] = Mesh{};
            }

            const BoundingBox box = GetMeshBoundingBox(model.meshes[mesh]);
            const Vector3 middle = Vector3Scale(Vector3Add(box.min, box.max), 0.5f);
            const Vector3 center = Vector3Transform(middle, transform);
            const float radius = Vector3Distance(center, Vector3Transform(box.max, transform));
            lists[static_cast<int>(surface)].push_back({id, mesh, transform, center, radius});
            if (solid) grid.add(model.meshes[mesh], transform);
            next++;
        }
    }
    cgltf_free(data);
}

// 🌱 Sprinkles random copies on the ground 👇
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

// 🧹 Frees every model 👇
void World::unload()
{
    for (LoadedModel &loaded : models) UnloadModel(loaded.model);
    models.clear();
    for (auto &list : lists) list.clear();
    grid.clear();
}
