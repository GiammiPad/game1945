#include "raylib.h"
#include "player.h"
#include "islands.h"
#include "gui.h"

#define PLAYER_SPEED 300.0f
#define ANIM_SPEED 12
#define ISLANDS_AMOUNT 4
#define ISLAND_TEXS 3
#define SCROLL_SPEED 100.0f
// Program main entry point
int main(void)
{
    const char* direc = GetApplicationDirectory();
    ChangeDirectory(direc);

    // Initialization
    const int screenWidth = 640;
    const int screenHeight = 480;
    float scrollY = 0.0f;
    const float scrollSpeed = SCROLL_SPEED;
    player_t player1;
    island_t islands[ISLANDS_AMOUNT];
    Texture2D island_texs[ISLAND_TEXS];
    gui_t gui;
    InitWindow(screenWidth, screenHeight, "1945");
    SetTargetFPS(80);               // Set our game to run at 60 frames-per-second
    
    Texture2D gui_tex=LoadTexture("assets/ui/bottom.png");
    Texture2D life_tex=LoadTexture("assets/player/myplane_strip3.png");
    Texture2D player_tex= LoadTexture("assets/player/myplane_strip3.png");
    Texture2D water_tex = LoadTexture("assets/map/water.png");
    island_texs[0] = LoadTexture("assets/map/island1.png");
    island_texs[1] = LoadTexture("assets/map/island2.png");
    island_texs[2] = LoadTexture("assets/map/island3.png");
    
    for (int i = 0; i < ISLANDS_AMOUNT; i++)
    {
        island_init(&islands[i], island_texs[GetRandomValue(0, ISLAND_TEXS)]);
    }
    player_init(&player1, player_tex, PLAYER_SPEED);
    gui_init(&gui, gui_tex, life_tex);
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        float dt = GetFrameTime();
        float island_scroll=scrollSpeed*dt;
        scrollY += scrollSpeed * dt;
        if (scrollY >= water_tex.height) scrollY -= water_tex.height;
        // Input
        player_input(&player1);
        
        // Update
        for (int i = 0; i < ISLANDS_AMOUNT; i++)
        {
            island_update(&islands[i],island_scroll,island_texs[GetRandomValue(0, ISLAND_TEXS)]);
        }
        player_update(&player1, dt);
        if (player1.is_shooting) {
            // TODO: spawn a bullet with cooldown
        }
        // Draw
        BeginDrawing();
            ClearBackground(BLACK);
            for (int y = -water_tex.height; y < screenHeight; y += water_tex.height)
            {
                for (int x = 0; x < screenWidth; x += water_tex.width)
                {
                    DrawTexture(water_tex, x, y + (int)scrollY, WHITE);
                }
            }
            for (int i = 0; i < ISLANDS_AMOUNT; i++)
            {
                island_draw(&islands[i]);
            }
            gui_draw(&gui,&player1);
            player_draw(&player1);
            DrawFPS(10, 10);
        EndDrawing();
    }

    // De-Initialization
    player_destroy(&player1);
    UnloadTexture(water_tex); 
    for (int i = 0; i < ISLAND_TEXS; i++)
    {
        UnloadTexture(island_texs[i]);
    }
    
    CloseWindow();        // Close window and OpenGL context

    return 0;
}