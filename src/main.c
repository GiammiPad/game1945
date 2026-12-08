#include "raylib.h"
#include "player.h"

#define PLAYER_SPEED 400.0f
#define ANIM_SPEED 8 

// Program main entry point
int main(void)
{
    const char* direc = GetApplicationDirectory();
    ChangeDirectory(direc);
    // Initialization
    const int screenWidth = 1200;
    const int screenHeight = 675;
    char title[100];
    player_t player1;

    InitWindow(1200, 675, "1945");
    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second

    if (!player_init(&player1, "assets/player/myplane_strip3.png", PLAYER_SPEED, ANIM_SPEED)) {
        CloseWindow();
        return 1;
    }

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        float dt = GetFrameTime();

        // Input
        player_input(&player1);

        // Update
        player_update(&player1, dt);
        if (player1.is_shooting) {
            // TODO: spawn a bullet with cooldown
        }

        // Draw
        BeginDrawing();
            ClearBackground(BLACK);
            player_draw(&player1);
            DrawFPS(10, 10);
        EndDrawing();
    }

    // De-Initialization
    player_destroy(&player1);
    CloseWindow();        // Close window and OpenGL context

    return 0;
}