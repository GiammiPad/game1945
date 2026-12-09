#include "islands.h"
#include "raylib.h"
#include <stdbool.h>

#define MAX_SPACING_MULT 4
void island_init(island_t* island, const Texture2D tex){
    island->pos=(Vector2){(float)GetRandomValue(0,GetScreenWidth()-tex.width), (float)GetRandomValue(0,GetScreenHeight()-tex.height)};
    island->tex = tex;
    island->is_visible=false;
}

void island_reset(island_t* island,Texture2D tex){
    island->pos.x = (float)GetRandomValue(0,GetScreenWidth()-island->tex.width);
    island->pos.y = (float)GetRandomValue(-island->tex.height*MAX_SPACING_MULT, -island->tex.height);
    island->tex=tex;
}

void island_update(island_t* island, float scrollSpeed,Texture2D tex){
    island->pos.y += scrollSpeed;
    if(island->pos.y >= GetScreenHeight()){
        island_reset(island, tex);
    }
    island->is_visible=island->pos.y > -island->tex.height;
}

void island_draw(island_t* island){
    if(island->is_visible) DrawTexture(island->tex, (int)island->pos.x, (int)island->pos.y,WHITE);
}