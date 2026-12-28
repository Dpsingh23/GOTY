#pragma once
#include "player.h"
#include "renderer.h"
#include "world.h"

// Owns everything and decides what happens in each frame.
class Game {
public:
    void load();
    void update(float dt);
    void draw() const;
    void unload();

private:
    Renderer renderer;
    World world;
    Player player;
};
