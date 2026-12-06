#include "raylib.h"
#include "player.h"
#include <stdio.h>
#define PLAYER_SPEED 8.0f
#define ANIM_SPEED 8 
//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    const char* direc = GetApplicationDirectory();
    ChangeDirectory(direc);
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 1200;
    const int screenHeight = 675;
    char title[100];
    player_t player1;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");
    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    player_init(&player1, "assets/player/myplane_strip3.png", PLAYER_SPEED, ANIM_SPEED);
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Input
        player_input(&player1);
        // Update
        //----------------------------------------------------------------------------------
        // TODO: Update your variables here
        float deltaTime = GetFrameTime();
        int fps = GetFPS();
        sprintf(title, "Delta: %f - FPS: %d", deltaTime, fps);
        SetWindowTitle(title);
        //----------------------------------------------------------------------------------
        player_update(&player1);
        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
            ClearBackground(BLACK);
            player_draw(&player1);
        
        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    player_destroy(&player1);
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}