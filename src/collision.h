#pragma once
#include "raylib.h"
#include <vector>

// Fast ground lookups. Triangles of solid models are sorted into a grid once,
// so a query only tests the few under that spot instead of every triangle.
// 🧱 Splits the map into squares so ground checks are fast 👇
class CollisionGrid {
public:
    void add(const Mesh &mesh, Matrix transform);  // 👉 ➕ add a mesh's triangles
    void build();  // 👉 🏗️ sort triangles into squares
    void clear();  // 👉 🗑️ empty it

    // Highest surface at (x, z) that isn't above maxY. False if there is none.
    bool heightAt(float x, float z, float maxY, float &height) const;  // 👉 📏 ground height at a point
    float bottom() const { return lowest; }  // 👉 🕳️ lowest point of the map

private:
    struct Triangle { Vector3 a, ab, ac; float invDet; };  // 👉 🔺 one corner, two edges, a precomputed number

    std::vector<Triangle> triangles;  // 👉 📚 all triangles
    std::vector<int> cellStart, cellItems;  // 👉 🗂️ which triangles are in which square
    float minX = 0.0f, minZ = 0.0f, cellSize = 1.0f, lowest = 0.0f;  // 👉 📐 grid corner, square size, lowest height
    int columns = 0, rows = 0;  // 👉 🔢 grid size
};
