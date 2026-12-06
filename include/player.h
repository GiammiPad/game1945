#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

typedef struct player {
    Texture2D texture;
    Rectangle rec;
    Vector2 position;
    Vector2 direction;
    float speed;
    int current_frame;
    int frames_counter;
    int frames_speed;
} player_t;

void player_init(player_t* player, const char* texture_path, float speed,int anim_speed);
void player_input(player_t* player);
void player_update(player_t* player);
void player_draw(player_t* player);
void player_destroy(player_t* player);

void heal_player();
#endif //PLAYER_H