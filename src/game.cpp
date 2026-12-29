#include "game.h"
#include "config.h"

// Loads every .glb in a folder. Each file already holds its place from Blender,
// so they all get the same transform as the terrain and line up with it.
static void loadLevelFolder(World &world, const Renderer &renderer,
                            const char *folder, Surface surface, bool solid)
{
    if (!DirectoryExists(folder)) return;
    const FilePathList files = LoadDirectoryFilesEx(folder, ".glb", false);
    for (unsigned int i = 0; i < files.count; i++) {
        const int model = world.loadModel(files.paths[i], renderer, surface);
        world.place(model, {0.0f, 0.0f, 0.0f}, cfg::TERRAIN_YAW, cfg::TERRAIN_SCALE, solid);
    }
    UnloadDirectoryFiles(files);
}

void Game::load()
{
    renderer.load();

    // Level setup: load each model once, then place it as often as you like
    const int terrain = world.loadModel("assets/models/terrain1.glb", renderer);
    world.place(terrain, {0.0f, 0.0f, 0.0f}, cfg::TERRAIN_YAW, cfg::TERRAIN_SCALE, true);
    loadLevelFolder(world, renderer, "assets/level/solid", Surface::Solid, true);      // stand on / bump into
    loadLevelFolder(world, renderer, "assets/level/decor", Surface::TwoSided, false);  // walk through
    world.bakeCollision();

    player.spawn(cfg::SPAWN);
}

void Game::update(float dt)
{
    // Cap dt so a hitch (loading, dragging the window) can't teleport the player
    player.update(dt > 0.05f ? 0.05f : dt, world.ground());
}

void Game::draw() const
{
    BeginDrawing();
    ClearBackground(cfg::SKY_COLOR);
    renderer.draw(world, player.camera(), player.flashlight());
    EndDrawing();
}

void Game::unload()
{
    world.unload();
    renderer.unload();
}
