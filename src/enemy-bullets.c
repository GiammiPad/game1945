#include "enemy-bullets.h"
#include "raylib.h"

void ebullets_init(ebullet_t* b, size_t size, Texture2D tex, float speed)
{
    for (size_t i = 0; i < size; i++)
    {
        b[i].pos = (Vector2){-200.0f, -200.0f};
        b[i].rec = (Rectangle){b[i].pos.x, b[i].pos.y, (float)tex.width, (float)tex.height};
        b[i].speed = speed;
        b[i].active = false;
    }
}

void ebullets_update(ebullet_t* b, size_t size, float dt)
{
    for (size_t i = 0; i < size; i++)
    {
        if (!b[i].active) continue;
        b[i].pos.y += b[i].speed * dt;   // enemy bullets travel DOWN
        b[i].rec.x = b[i].pos.x;
        b[i].rec.y = b[i].pos.y;
        if (b[i].pos.y >= GetScreenHeight()) b[i].active = false;
    }
}

void ebullets_draw(const ebullet_t* b, size_t size, Texture2D tex)
{
    for (size_t i = 0; i < size; i++)
    {
        if (b[i].active) DrawTextureV(tex, b[i].pos, WHITE);
    }
}

void ebullets_enable(ebullet_t* b, size_t size, Vector2 spawn_pos)
{
    for (size_t i = 0; i < size; i++)
    {
        if (!b[i].active)
        {
            b[i].pos = (Vector2){spawn_pos.x - b[i].rec.width * 0.5f, spawn_pos.y};
            b[i].rec.x = b[i].pos.x;
            b[i].rec.y = b[i].pos.y;
            b[i].active = true;
            break;
        }
    }
}
