#include "game.h"
#include "config.h"

void Game::load()
{
    renderer.load();

    // Level setup: load each model once, then place it as often as you like
    const int terrain = world.loadModel("assets/models/terrain1.glb", renderer);
    world.place(terrain, {0.0f, 0.0f, 0.0f}, cfg::TERRAIN_YAW, cfg::TERRAIN_SCALE, true);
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
