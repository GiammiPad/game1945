#include "raylib.h"
#include "player.h"

#define PLAYER_SPEED 400.0f
#define ANIM_SPEED 8 
#define TILE_SIZE 30

// Program main entry point
int main(void)
{
    const char* direc = GetApplicationDirectory();
    ChangeDirectory(direc);
    // Initialization
    const int screenWidth = 1200;
    const int screenHeight = 675;
    char title[100];
    float scrollY = 0.0f;
    const float scrollSpeed = 60.0f;
    player_t player1;

    InitWindow(1200, 675, "1945");
    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second

    Texture2D water_tex = LoadTexture("assets/map/water.png");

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
        scrollY += scrollSpeed * dt;
        if (scrollY >= TILE_SIZE) scrollY -= TILE_SIZE;
        player_update(&player1, dt);
        if (player1.is_shooting) {
            // TODO: spawn a bullet with cooldown
        }

        // Draw
        BeginDrawing();
            ClearBackground(BLACK);
            DrawFPS(10, 10);
            
            for (int y = -TILE_SIZE; y < screenHeight; y += TILE_SIZE)
            {
                for (int x = 0; x < screenWidth; x += TILE_SIZE)
                {
                    DrawTexture(water_tex, x, y + (int)scrollY, WHITE);
                }
            }
            player_draw(&player1);
        EndDrawing();
    }

    // De-Initialization
    player_destroy(&player1);
    UnloadTexture(water_tex); 
    CloseWindow();        // Close window and OpenGL context

    return 0;
}