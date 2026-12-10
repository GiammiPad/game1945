#ifndef PBULLETS_H
#define PBULLETS_H

#include "raylib.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct pbullet
{
    Vector2 pos;
    Rectangle rec;
    float speed;
    bool active;
} pbullet_t;

void pbullets_init(pbullet_t* b, size_t size, Texture2D tex, float speed);
void pbullets_update(pbullet_t* b, size_t size, float dt);
void pbullets_draw(const pbullet_t* b, size_t size, Texture2D tex);
void pbullets_enable(pbullet_t* b, size_t size, Vector2 spawn_pos);

#endif //PBULLETS_H