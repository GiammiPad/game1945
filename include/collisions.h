#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "raylib.h"
#include "player.h"
#include "gui.h"
#include "enemies.h"
#include "enemy-bullets.h"
#include "player-bullets.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct collisions
{
    player_t* player;
    gui_t* gui;

    enemy_t* enemies;
    size_t enemy_count;
    const Texture2D* enemy_texs;
    size_t enemy_tex_count;

    pbullet_t* pbullets;
    size_t pbullet_count;

    ebullet_t* ebullets;
    size_t ebullet_count;

    bool game_over;
} collisions_t;

void collisions_init(collisions_t* c,player_t* player, gui_t* gui,enemy_t* enemies, size_t enemy_count,
                     const Texture2D* enemy_texs, size_t enemy_tex_count,pbullet_t* pbullets, size_t pbullet_count,ebullet_t* ebullets, size_t ebullet_count);
void collisions_update(collisions_t* c);

#endif //COLLISIONS_H
