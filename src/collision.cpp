#include "collision.h"
#include "raymath.h"
#include <cfloat>
#include <cmath>

// ➕ Stores a mesh's triangles in world positions 👇
void CollisionGrid::add(const Mesh &mesh, Matrix transform)
{
    const auto vertex = [&](int i) {  // 👉 📍 fetches one corner
        if (mesh.indices) i = mesh.indices[i];
        const float *v = &mesh.vertices[i * 3];
        return Vector3Transform({v[0], v[1], v[2]}, transform);
    };

    for (int t = 0; t < mesh.triangleCount; t++) {
        const Vector3 a = vertex(t * 3);
        const Vector3 ab = Vector3Subtract(vertex(t * 3 + 1), a);
        const Vector3 ac = Vector3Subtract(vertex(t * 3 + 2), a);
        const float det = ab.x * ac.z - ac.x * ab.z;  // 👉 🧮 flat area seen from above
        if (fabsf(det) < 1e-6f) continue;    // vertical face: nothing to stand on
        triangles.push_back({a, ab, ac, 1.0f / det});  // 👉 ✅ keep it
    }
}

// 🏗️ Sorts every triangle into grid squares 👇
void CollisionGrid::build()
{
    columns = rows = 0;
    lowest = 0.0f;
    if (triangles.empty()) return;

    float maxX = -FLT_MAX, maxZ = -FLT_MAX;
    minX = minZ = lowest = FLT_MAX;
    for (const Triangle &t : triangles) {
        for (const Vector3 &p : {t.a, Vector3Add(t.a, t.ab), Vector3Add(t.a, t.ac)}) {
            minX = fminf(minX, p.x);
            minZ = fminf(minZ, p.z);
            maxX = fmaxf(maxX, p.x);
            maxZ = fmaxf(maxZ, p.z);
            lowest = fminf(lowest, p.y);
        }
    }

    // About one triangle per cell, with at most ~512 cells along a side
    const float width = maxX - minX, depth = maxZ - minZ;
    cellSize = fmaxf(sqrtf(width * depth / triangles.size()), fmaxf(width, depth) / 512.0f);  // 👉 📏 about one triangle per square
    columns = static_cast<int>(width / cellSize) + 1;
    rows = static_cast<int>(depth / cellSize) + 1;

    // Pass 0 counts the triangles in each cell, pass 1 fills them in
    cellStart.assign(columns * rows + 1, 0);
    std::vector<int> cursor;
    for (int pass = 0; pass < 2; pass++) {  // 👉 🔁 first count, then fill
        for (int i = 0; i < static_cast<int>(triangles.size()); i++) {
            const Triangle &t = triangles[i];
            const int x0 = static_cast<int>((t.a.x + fminf(0.0f, fminf(t.ab.x, t.ac.x)) - minX) / cellSize);
            const int x1 = static_cast<int>((t.a.x + fmaxf(0.0f, fmaxf(t.ab.x, t.ac.x)) - minX) / cellSize);
            const int z0 = static_cast<int>((t.a.z + fminf(0.0f, fminf(t.ab.z, t.ac.z)) - minZ) / cellSize);
            const int z1 = static_cast<int>((t.a.z + fmaxf(0.0f, fmaxf(t.ab.z, t.ac.z)) - minZ) / cellSize);

            for (int z = z0; z <= z1 && z < rows; z++) {
                for (int x = x0; x <= x1 && x < columns; x++) {
                    if (pass == 0) cellStart[z * columns + x + 1]++;
                    else cellItems[cursor[z * columns + x]++] = i;
                }
            }
        }
        if (pass == 0) {
            for (size_t c = 1; c < cellStart.size(); c++) cellStart[c] += cellStart[c - 1];
            cellItems.resize(cellStart.back());
            cursor = cellStart;
        }
    }
}

// 🗑️ Removes all collision 👇
void CollisionGrid::clear()
{
    triangles.clear();
    build();
}

// 📏 Highest surface at (x, z) below maxY; this is the collision check 👇
bool CollisionGrid::heightAt(float x, float z, float maxY, float &height) const
{
    const int cx = static_cast<int>(floorf((x - minX) / cellSize));  // 👉 🗺️ which square you're in
    const int cz = static_cast<int>(floorf((z - minZ) / cellSize));
    if (cx < 0 || cz < 0 || cx >= columns || cz >= rows) return false;

    bool found = false;
    const int cell = cz * columns + cx;
    for (int i = cellStart[cell]; i < cellStart[cell + 1]; i++) {
        const Triangle &t = triangles[cellItems[i]];
        const float px = x - t.a.x, pz = z - t.a.z;
        const float u = (px * t.ac.z - pz * t.ac.x) * t.invDet;  // 👉 🔺 u and v say if the point is inside the triangle
        const float v = (pz * t.ab.x - px * t.ab.z) * t.invDet;
        if (u < -1e-5f || v < -1e-5f || u + v > 1.00001f) continue;   // outside this triangle

        const float y = t.a.y + u * t.ab.y + v * t.ac.y;  // 👉 ⛰️ height at that point
        if (y <= maxY && (!found || y > height)) {
            height = y;
            found = true;
        }
    }
    return found;
}
