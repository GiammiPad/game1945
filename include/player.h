#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include "raylib.h"

typedef struct player {
    Texture2D texture;
    Rectangle rec;
    Rectangle collider;
    Vector2 position;
    Vector2 direction;
    float speed;
    int current_frame;
    float frame_timer;
    float frame_time;
    bool is_shooting;
    int current_hp;
    int max_hp;
    int lives;
    float shoot_timer;
} player_t;

void player_init(player_t* player, Texture2D tex, float speed);
void player_input(player_t* player);
void player_update(player_t* player, float dt);
void player_draw(const player_t* player);
void player_destroy(player_t* player);

#endif //PLAYER_H