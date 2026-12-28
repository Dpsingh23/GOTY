#pragma once
#include "raylib.h"
#include <vector>

// Fast ground lookups. Triangles of solid models are sorted into a grid once,
// so a query only tests the few under that spot instead of every triangle.
class CollisionGrid {
public:
    void add(const Mesh &mesh, Matrix transform);
    void build();                 // call after add(); safe to call again later
    void clear();

    // Highest surface at (x, z) that isn't above maxY. False if there is none.
    bool heightAt(float x, float z, float maxY, float &height) const;
    float bottom() const { return lowest; }

private:
    struct Triangle { Vector3 a, ab, ac; float invDet; };

    std::vector<Triangle> triangles;
    std::vector<int> cellStart, cellItems;   // compact "list of triangles per cell"
    float minX = 0.0f, minZ = 0.0f, cellSize = 1.0f, lowest = 0.0f;
    int columns = 0, rows = 0;
};
