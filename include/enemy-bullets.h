#ifndef EBULLETS_H
#define EBULLETS_H

#include "raylib.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct ebullet
{
    Vector2 pos;
    Rectangle rec;
    float speed;
    bool active;
} ebullet_t;

void ebullets_init(ebullet_t* b, size_t size, Texture2D tex, float speed);
void ebullets_update(ebullet_t* b, size_t size, float dt);
void ebullets_draw(const ebullet_t* b, size_t size, Texture2D tex);
void ebullets_enable(ebullet_t* b, size_t size, Vector2 spawn_pos);

#endif //EBULLETS_H
