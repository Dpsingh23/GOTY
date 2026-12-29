#include "config.h"
#include "game.h"
#include "raylib.h"

// 🚪 The game starts here: open the window, run the loop, clean up 👇
int main()
{
    InitWindow(cfg::SCREEN_WIDTH, cfg::SCREEN_HEIGHT, cfg::TITLE);  // 👉 🪟 creates the window
    ChangeDirectory(GetApplicationDirectory());  // 👉 📁 so assets/ is always found
    if (cfg::FULLSCREEN) ToggleFullscreen();  // 👉 🖥️ fullscreen if enabled
    SetTargetFPS(cfg::TARGET_FPS);  // 👉 ⏱️ caps the frame rate
    DisableCursor();  // 👉 🖱️ hides and locks the mouse

    Game game;  // 👉 🎮 the whole game lives in here
    game.load();  // 👉 📦 load models and shaders once
    while (!WindowShouldClose()) {  // 👉 🔁 repeats every frame until Esc
        game.update(GetFrameTime());  // 👉 🧠 move things
        game.draw();  // 👉 🎨 show things
    }
    game.unload();  // 👉 🧹 free memory
    CloseWindow();  // 👉 👋 close the window
}
