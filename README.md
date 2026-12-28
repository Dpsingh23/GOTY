# GOTY (working title)

## Run (Arch)

    sudo pacman -S --needed base-devel cmake raylib   # first time only
    cd ~/Project/GOTY
    rm -rf build
    cmake -S . -B build
    cmake --build build -j$(nproc)
    ./build/goty

WASD move, mouse look, Shift sprint, Space jump, F flashlight, Esc quit.

## Where things live

- `src/config.h`: every number you might tweak
- `src/game.cpp`: level setup and frame order
- `src/player.cpp`: movement, stamina, jumping, flashlight
- `src/world.cpp`: loading, placing and scattering models
- `src/collision.cpp`: fast ground lookups
- `src/renderer.cpp`: shaders, off-screen culling, drawing
- `src/mal.cpp`: parked code (compiled, unused)

## Add a model

Put it in `assets/models/`, then add to `Game::load()` after `bakeCollision()`:

```cpp
const int rock = world.loadModel("assets/models/rock1.glb", renderer);

float y = 0;
world.ground().heightAt(10, 5, 1000, y);        // ground height at x=10, z=5
world.place(rock, {10, y, 5}, 0, 1.0f, true);   // true = solid
world.bakeCollision();                          // again, after adding solids

// many copies: {tries, area, minScale, maxScale, keepClear, radius}
world.scatter(rock, {200, 150.0f, 0.8f, 1.4f, {0, 0, 0}, 10.0f});
```

Keep each mesh under 65,535 vertices: raylib uses 16-bit indices.

## Add a mechanic

Create a new `.h` and `.cpp` in `src/` (CMake finds it by itself),
then call it from `Game::update()` or `Game::draw()`.

## Rename the game

Change `project(goty ...)` in `CMakeLists.txt` and `TITLE` in `src/config.h`.

## Before sharing the game

Configure with `-DNATIVE_CPU=OFF`, and ship a real copy of `assets/`
next to the program (`build/assets` is only a link).
# GOTY
