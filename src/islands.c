#include "islands.h"
#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>

#define MAX_SPACING_MULT 4
void island_init(island_t* island, const Texture2D tex){
    island->pos=(Vector2){(float)GetRandomValue(0,GetScreenWidth()-tex.width), (float)GetRandomValue(0,GetScreenHeight()-tex.height)};
    island->tex = tex;
    island->is_visible=false;
}

static void island_reset(island_t* island,Texture2D tex){
    // printf("ID: %d\n", tex.id);
    // printf("WIDTH: %d\n", tex.width);
    // printf("HEIGHT: %d\n", tex.height);
    island->tex=tex;
    island->pos.x = (float)GetRandomValue(0,GetScreenWidth()-tex.width);
    island->pos.y = (float)GetRandomValue(-tex.height*MAX_SPACING_MULT, -tex.height);
}

void island_update(island_t* island, float scrollSpeed,Texture2D tex){
    island->pos.y += scrollSpeed;
    island->is_visible=island->pos.y > -island->tex.height;
    if(island->pos.y >= GetScreenHeight()) island_reset(island, tex);
}

void island_draw(island_t* island){
    if(island->is_visible) DrawTexture(island->tex, (int)island->pos.x, (int)island->pos.y,WHITE);
}