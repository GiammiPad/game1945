#include "player.h"
#include "raylib.h"
#include "raymath.h"
#include <math.h>

#define ANIM_FPS 8
#define FRAME_COUNT 3 //must match number of drawings in the sprite-sheet
#define MAX_HP 10
#define STARTING_HP MAX_HP
#define LIVES 10

void player_init(player_t* player, Texture2D tex, float speed){
    *player = (player_t){0};
    player->texture = tex;
    player->rec = (Rectangle){
        0.0f, 0.0f,
        (float)player->texture.width / FRAME_COUNT,
        (float)player->texture.height};
    player->position = (Vector2){
        GetScreenWidth()  * 0.5f - player->rec.width  * 0.5f,
        GetScreenHeight() * 0.5f - player->rec.height * 0.5f
    };
     player->collider = (Rectangle){
        player->position.x, player->position.y,
        player->rec.width, player->rec.height
    };
    player->speed = speed;
    player->frame_time = (ANIM_FPS > 0) ? 1.0f / ANIM_FPS : 0.0f;

    player->max_hp= MAX_HP;
    player->current_hp= STARTING_HP/*player->max_hp*/;
    player->lives=3;
    player->shoot_timer = 0;
}
void player_input(player_t* player){
    player->direction.x = (float)IsKeyDown(KEY_RIGHT) - (float)IsKeyDown(KEY_LEFT);
    player->direction.y = (float)IsKeyDown(KEY_DOWN) - (float)IsKeyDown(KEY_UP);
    player->is_shooting = IsKeyDown(KEY_X);
}
void player_update(player_t* player, float dt){
    
    //Movement
    if (player->direction.x != 0.0f || player->direction.y != 0.0f) {
        Vector2 dir = Vector2Normalize(player->direction);
        player->position = Vector2Add(player->position, Vector2Scale(dir, player->speed * dt));
        //Screen border check
        player->position.x = Clamp(player->position.x, 0.0f, GetScreenWidth()  - player->rec.width);
        player->position.y = Clamp(player->position.y, 0.0f, GetScreenHeight()-76-player->rec.height);
        player->collider.x = player->position.x;
        player->collider.y = player->position.y;
    }
    //shooting
    if (player->shoot_timer > 0.0f) player->shoot_timer -= dt;
    //Animation
    if (player->frame_time > 0.0f){
        player->frame_timer += dt;
        while (player->frame_timer >= player->frame_time){
            player->frame_timer -= player->frame_time;
            player->current_frame = (player->current_frame + 1) % FRAME_COUNT;
        }
        player->rec.x = player->current_frame * player->rec.width;
    }
}
void player_draw(const player_t* player){
    Vector2 pos = {roundf(player->position.x), roundf(player->position.y)};
    DrawTextureRec(player->texture, player->rec, pos, WHITE);
}
void player_destroy(player_t* player){
    UnloadTexture(player->texture);
    *player = (player_t){0};
}