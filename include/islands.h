#ifndef ISLANDS_H
#define ISLANDS_H

#include "raylib.h"
#include <stdbool.h>

typedef struct island {
    Vector2 pos;
    Texture2D tex;
    bool is_visible;
} island_t;

void island_init(island_t* island, const Texture2D tex);
void island_reset(island_t* island,const Texture2D tex);
void island_update(island_t* island, float scrollSpeed,const Texture2D tex);
void island_draw(island_t* island);

#endif //ISLANDS_H