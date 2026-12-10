#ifndef GUI_H
#define GUI_H

#include "raylib.h"
#include "player.h"

typedef struct gui
{
    Vector2 gui_pos;
    Texture2D gui_tex;
    Texture2D life_tex;
    Rectangle healthbar;
    int score;
} gui_t;

void gui_init(gui_t* gui, Texture2D gtex, Texture2D ltex);
void gui_draw(gui_t* gui, player_t* p);

#endif //GUI_H