#include "player.h"
#include "raylib.h"
#include "raymath.h"
#include <math.h>
#include <stdio.h>

void player_init(player_t* player, const char* texture_path, float speed,int anim_speed){
    player->texture = LoadTexture(texture_path);
    player->position = (Vector2){GetScreenWidth()*0.5f, GetScreenHeight()*0.5f};
    player->direction = (Vector2){0.0f,0.0f};
    player->rec = (Rectangle){ 0.0f, 0.0f, (float)player->texture.width/3, (float)player->texture.height };
    player->speed = speed;
    player->current_frame = 0;
    player->frames_counter = 0;
    player->frames_speed = anim_speed;
}
void player_input(player_t* player){
    if(IsKeyDown(KEY_RIGHT) && IsKeyDown(KEY_LEFT)) player->direction.x = 0.0f;
    else if (IsKeyDown(KEY_RIGHT)) player->direction.x = 1.0f;
    else if (IsKeyDown(KEY_LEFT)) player->direction.x = -1.0f;
    else player->direction.x = 0.0f;
    if (IsKeyDown(KEY_DOWN) && IsKeyDown(KEY_UP)) player->direction.y = 0.0f;
    else if (IsKeyDown(KEY_DOWN)) player->direction.y = 1.0f;
    else if (IsKeyDown(KEY_UP)) player->direction.y = -1.0f;
    else player->direction.y = 0.0f;
    if(IsKeyDown(KEY_X)) printf("PEW");
}
void player_update(player_t* player){
    
    //Movement
    player->direction = Vector2Normalize(player->direction);
    Vector2 scaled_dir = Vector2Scale(player->direction, player->speed);
    player->position = Vector2Add(player->position, scaled_dir);

    //Screen border check
    Vector2 delta;
    delta.x=fmin(GetScreenWidth()-(player->position.x+player->rec.width),fmax(0-player->position.x,0));
    delta.y=fmin(GetScreenHeight()-(player->position.y+player->rec.height),fmax(0-player->position.y,0));
    player->position = Vector2Add(player->position, delta);

    //Animation
    player->frames_counter++;
    if (player->frames_counter >= (60/player->frames_speed))
    {
        player->frames_counter = 0;
        player->current_frame++;
        if (player->current_frame > 2) player->current_frame = 0;
        player->rec.x = (float)player->current_frame*(float)player->texture.width/3;
    }
}
void player_draw(player_t* player){
    DrawTextureRec(player->texture,player->rec,player->position,WHITE);
}
void player_destroy(player_t* player){
    UnloadTexture(player->texture);
    player->position = (Vector2){GetScreenWidth()*0.5f, GetScreenHeight()*0.5f};
    player->direction = (Vector2){0.0f,0.0f};
    player->current_frame = 0;
    player->frames_counter = 0;
    player->frames_speed = 8;
}