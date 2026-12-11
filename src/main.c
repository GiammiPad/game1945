#include "raylib.h"
#include "player.h"
#include "islands.h"
#include "gui.h"
#include "player-bullets.h"
#include "enemies.h"
#include "enemy-bullets.h"
#include "collisions.h"

//Player vars
#define PLAYER_SPEED 300.0f
#define SHOOT_COOLDOWN 0.25f
#define ANIM_SPEED 15
#define WING_OFFSET 6.0f //don't touch this

//player bullets
#define PBULLET_POOL 200
#define PBULLET_SPEED 400.0f //must be higher than player speed

//Enemy vars
#define ENEMIES_AMOUNT 5
#define ENEMY_MIN_SPEED 80.0f
#define ENEMY_MAX_SPEED 150.0f
#define ENEMY_TEXS 3 //don't touch this

//enemy-bullet vars
#define EBULLET_POOL 100
#define EBULLET_SPEED 250.0f

//everything regarding the background
#define SCROLL_SPEED 100.0f
#define ISLANDS_AMOUNT 3
#define ISLAND_TEXS 3 //don't touch this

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
    pbullet_t pbullets[PBULLET_POOL];
    Texture2D enemy_texs[ENEMY_TEXS];
    enemy_t enemies[ENEMIES_AMOUNT];
    ebullet_t ebullets[EBULLET_POOL];
    collisions_t collisions;

    InitWindow(screenWidth, screenHeight, "1945");
    SetTargetFPS(80); // Set our game to run at 60 frames-per-second
    
    Texture2D player_tex= LoadTexture("assets/player/myplane_strip3.png");
    Texture2D life_tex=LoadTexture("assets/ui/life.png");
    Texture2D bullet_tex = LoadTexture("assets/player/bullet.png");
    enemy_texs[0] = LoadTexture("assets/enemy/enemy1_strip3.png"); 
    enemy_texs[1] = LoadTexture("assets/enemy/enemy2_strip3.png"); 
    enemy_texs[2] = LoadTexture("assets/enemy/enemy3_strip3.png");
    Texture2D ebullet_tex = LoadTexture("assets/enemy/enemybullet1.png"); 
    Texture2D gui_tex=LoadTexture("assets/ui/bottom.png");
    Texture2D water_tex = LoadTexture("assets/map/water.png");
    island_texs[0] = LoadTexture("assets/map/island1.png");
    island_texs[1] = LoadTexture("assets/map/island2.png");
    island_texs[2] = LoadTexture("assets/map/island3.png");
    
    for (int i = 0; i < ISLANDS_AMOUNT; ++i)
    {
        island_init(&islands[i], island_texs[GetRandomValue(0, ISLAND_TEXS-1)]);
    }
    player_init(&player1, player_tex, PLAYER_SPEED);
    gui_init(&gui, gui_tex, life_tex);
    pbullets_init(pbullets, PBULLET_POOL, bullet_tex, PBULLET_SPEED);
    enemies_init(enemies, ENEMIES_AMOUNT, enemy_texs, ENEMY_TEXS, ENEMY_MIN_SPEED, ENEMY_MAX_SPEED);
    ebullets_init(ebullets, EBULLET_POOL, ebullet_tex, EBULLET_SPEED);
    collisions_init(&collisions, &player1, &gui,enemies, ENEMIES_AMOUNT, enemy_texs, ENEMY_TEXS,
                pbullets, PBULLET_POOL, ebullets, EBULLET_POOL);
    
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        float dt = GetFrameTime();
        float island_scroll=scrollSpeed*dt;
        scrollY += scrollSpeed * dt;
        if (scrollY >= water_tex.height) scrollY -= water_tex.height;
        
        // Input
        pbullets_update(pbullets, PBULLET_POOL, dt);
        if (!collisions.game_over)
        {
            player_input(&player1);
            // Update
            player_update(&player1, dt);
            if (player1.is_shooting && player1.shoot_timer <= 0.0f) {
                if (player1.is_shooting && player1.shoot_timer <= 0.0f) {
                    float y = player1.position.y - bullet_tex.height;
                    Vector2 left_pos  = { player1.position.x + WING_OFFSET, y };
                    Vector2 right_pos = { player1.position.x + player1.rec.width - bullet_tex.width - WING_OFFSET, y };
                    pbullets_enable(pbullets, PBULLET_POOL, left_pos);
                    pbullets_enable(pbullets, PBULLET_POOL, right_pos);
                    player1.shoot_timer = SHOOT_COOLDOWN;
                }
            }
        }
        enemies_update(enemies, ENEMIES_AMOUNT, enemy_texs, ENEMY_TEXS, ebullets, EBULLET_POOL, dt);
        ebullets_update(ebullets, EBULLET_POOL, dt);
        collisions_update(&collisions);
        for (int i = 0; i < ISLANDS_AMOUNT; i++) island_update(&islands[i],island_scroll,island_texs[GetRandomValue(0, ISLAND_TEXS-1)]);

        //Draw
        BeginDrawing();
        ClearBackground(BLACK);
        for (int y = -water_tex.height; y < screenHeight; y += water_tex.height)
        {
            for (int x = 0; x < screenWidth; x += water_tex.width)
            {
                DrawTexture(water_tex, x, y + (int)scrollY, WHITE);
            }
        }
        for (int i = 0; i < ISLANDS_AMOUNT; i++) island_draw(&islands[i]);
        if (!collisions.game_over) player_draw(&player1);
        enemies_draw(enemies, ENEMIES_AMOUNT, enemy_texs);
        ebullets_draw(ebullets, EBULLET_POOL, ebullet_tex);
        pbullets_draw(pbullets,PBULLET_POOL,bullet_tex);
        gui_draw(&gui,&player1);
        if (collisions.game_over)
        {
            const char* msg = "GAME OVER";
            int size = 40;
            DrawText(msg, (screenWidth - MeasureText(msg, size)) / 2, screenHeight / 2 - size / 2, size, RED);
        }
        EndDrawing();
    }
    
    // De-Initialization
    for (int i = 0; i < ISLAND_TEXS; i++)
    {
        UnloadTexture(island_texs[i]);
    }
    for (int i = 0; i < ENEMY_TEXS; i++)
    {
        UnloadTexture(enemy_texs[i]);
    }
    player_destroy(&player1);
    UnloadTexture(water_tex); 
    UnloadTexture(bullet_tex);
    UnloadTexture(ebullet_tex);
    UnloadTexture(gui_tex);
    UnloadTexture(life_tex);

    CloseWindow();        // Close window and OpenGL context
    
    return 0;
}