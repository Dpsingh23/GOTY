#include "config.h"
#include "game.h"
#include "raylib.h"

int main()
{
    InitWindow(cfg::SCREEN_WIDTH, cfg::SCREEN_HEIGHT, cfg::TITLE);
    ChangeDirectory(GetApplicationDirectory());   // finds assets/ wherever you launch from
    if (cfg::FULLSCREEN) ToggleFullscreen();
    SetTargetFPS(cfg::TARGET_FPS);
    DisableCursor();

    Game game;
    game.load();
    while (!WindowShouldClose()) {                // Esc quits
        game.update(GetFrameTime());
        game.draw();
    }
    game.unload();
    CloseWindow();
}
