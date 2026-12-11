#include "gui.h"
#include "player.h"
#include "raylib.h"

#define HP_WIDTH 124
#define HP_HEIGHT 8

void gui_init(gui_t* gui, Texture2D gtex, Texture2D ltex){
    gui->gui_tex=gtex;
    gui->life_tex=ltex;
    gui->gui_pos=(Vector2){0.0f,(float)GetScreenHeight()-76.0f};
    gui->healthbar=(Rectangle){gui->gui_pos.x+13,gui->gui_pos.y+46.0f,HP_WIDTH,HP_HEIGHT};
    gui->score=2000;
}
void gui_draw(gui_t* gui, player_t* p){
        float ratio = 0.0f;
    if (p->max_hp > 0) ratio = (float)p->current_hp / (float)p->max_hp;

    if (ratio < 0.0f) ratio = 0.0f;
    if (ratio > 1.0f) ratio = 1.0f;
    DrawTextureEx(gui->gui_tex,gui->gui_pos, 0.0f, 1.0f,WHITE);
    Vector2 pos=(Vector2){30.0f,(float)GetScreenHeight()-70.0f};
    for (int i = 0; i < p->lives; i++)
    {
        DrawTextureEx(gui->life_tex,pos, 0.0f, 1.0f,WHITE);
        pos.x+=30.0f;
    }
    DrawRectangle((int)gui->healthbar.x, (int)gui->healthbar.y,(int)(gui->healthbar.width * ratio), (int)gui->healthbar.height, RED);
    DrawText(TextFormat("%d", gui->score), 237, 413, 20, YELLOW);
}
