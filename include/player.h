#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include "raylib.h"

typedef struct player {
    Texture2D texture;
    Rectangle rec;
    Vector2 position;
    Vector2 direction;
    float speed;
    int frame_count;
    int current_frame;
    float frame_timer;
    float frame_time;
    bool is_shooting;
} player_t;

bool player_init(player_t* player, const char* texture_path, float speed,int anim_fps);
void player_input(player_t* player);
void player_update(player_t* player, float dt);
void player_draw(const player_t* player);
void player_destroy(player_t* player);

#endif //PLAYER_H