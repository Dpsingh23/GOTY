#include "game.h"
#include "config.h"
#include "raymath.h"

// Loads every .glb in a folder. Each file already holds its place from Blender,
// so they all get the same transform as the terrain and line up with it.
// 🗺️ Loads every Blender .glb in a folder, already in place 👇
static void loadLevelFolder(World &world, const Renderer &renderer,
                            const char *folder, Surface surface, bool solid)
{
    if (!DirectoryExists(folder)) return;  // 👉 🤷 no folder, nothing to do
    const Matrix level = MatrixMultiply(MatrixScale(cfg::TERRAIN_SCALE, cfg::TERRAIN_SCALE, cfg::TERRAIN_SCALE),  // 👉 📐 same size and turn as the terrain
                                        MatrixRotateY(DEG2RAD * cfg::TERRAIN_YAW));
    const FilePathList files = LoadDirectoryFilesEx(folder, ".glb", false);  // 👉 📋 list of .glb files
    for (unsigned int i = 0; i < files.count; i++) {
        world.placeCopies(files.paths[i], renderer, surface, level, solid);  // 👉 🌲 linked copies share one mesh
    }
    UnloadDirectoryFiles(files);  // 👉 🧹 free the list
}

// 📦 Builds the level once at startup 👇
void Game::load()
{
    renderer.load();

    // Level setup: load each model once, then place it as often as you like
    const int terrain = world.loadModel("assets/models/terrain1.glb", renderer);  // 👉 ⛰️ the ground model
    world.place(terrain, {0.0f, 0.0f, 0.0f}, cfg::TERRAIN_YAW, cfg::TERRAIN_SCALE, true);  // 👉 📍 put it down, solid
    loadLevelFolder(world, renderer, "assets/level/solid", Surface::Solid, true);  // 👉 🪨 stand on / bump into
    loadLevelFolder(world, renderer, "assets/level/decor", Surface::TwoSided, false);  // 👉 🌿 walk through
    world.bakeCollision();  // 👉 🧱 build the collision grid

    player.spawn(cfg::SPAWN);  // 👉 🪂 drop the player in
}

// 🧠 One step of game logic (dt = seconds since last frame) 👇
void Game::update(float dt)
{
    // Cap dt so a hitch (loading, dragging the window) can't teleport the player
    player.update(dt > 0.05f ? 0.05f : dt, world.ground());
}

// 🎨 Draws one frame 👇
void Game::draw() const
{
    BeginDrawing();
    ClearBackground(cfg::SKY_COLOR);
    renderer.draw(world, player.camera(), player.flashlight());
    EndDrawing();
}

// 🧹 Frees models and shaders 👇
void Game::unload()
{
    world.unload();
    renderer.unload();
}
