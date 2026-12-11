#include "enemies.h"
#include "raylib.h"
#include "enemy-bullets.h"
#include <math.h>

#define ENEMY_SPAWN_RANGE 400     
#define ENEMY_SPAWN_ATTEMPTS 10   
#define ENEMY_ANIM_FPS 8
#define ENEMY_FRAME_COUNT 3
#define ENEMY_SHOOT_MIN_DELAY .5f
#define ENEMY_SHOOT_MAX_DELAY 1.5f

static bool enemy_overlaps_any(const enemy_t* e, size_t size, size_t self)
{
    for (size_t j = 0; j < size; j++)
    {
        if (j == self) continue;
        if (CheckCollisionRecs(e[self].rec, e[j].rec)) return true;
    }
    return false;
}

void enemy_reset(enemy_t* e, size_t size, size_t self,
                        const Texture2D* texs, size_t tex_count)
{
    enemy_t* en = &e[self];

    en->tex_index = GetRandomValue(0, (int)tex_count - 1);
    Texture2D tex = texs[en->tex_index];

    en->rec.width = (float)tex.width / ENEMY_FRAME_COUNT;
    en->rec.height = (float)tex.height;
    int w = (int)en->rec.width;
    int h = (int)en->rec.height;

    for (int attempt = 0; attempt < ENEMY_SPAWN_ATTEMPTS; attempt++)
    {
        en->pos.x = (float)GetRandomValue(0, GetScreenWidth() - w);
        en->pos.y = (float)GetRandomValue(-ENEMY_SPAWN_RANGE - h, -h);
        en->rec.x = en->pos.x;
        en->rec.y = en->pos.y;

        if (!enemy_overlaps_any(e, size, self)) break;
    }

    float t = (float)GetRandomValue(0, 1000) / 1000.0f;
    en->speed = en->min_speed + t * (en->max_speed - en->min_speed);
        t = (float)GetRandomValue(0, 1000) / 1000.0f;
    en->shoot_timer = ENEMY_SHOOT_MIN_DELAY + t * (ENEMY_SHOOT_MAX_DELAY - ENEMY_SHOOT_MIN_DELAY);
    en->current_frame = GetRandomValue(0, ENEMY_FRAME_COUNT - 1);
    en->frame_timer = 0.0f;
    en->is_visible = false;
}

void enemies_init(enemy_t* e, size_t size,
                const Texture2D* texs, size_t tex_count,
                float min_speed, float max_speed)
{
    for (size_t i = 0; i < size; i++)
    {
        e[i].rec = (Rectangle){-10000.0f, -10000.0f, 0.0f, 0.0f};
        e[i].pos = (Vector2){-10000.0f, -10000.0f};
        e[i].min_speed = min_speed;
        e[i].max_speed = max_speed;
        e[i].is_visible = false;
    }
    for (size_t i = 0; i < size; i++) enemy_reset(e, size, i, texs, tex_count);
}

void enemies_update(enemy_t* e, size_t size, const Texture2D* texs, size_t tex_count,
                    ebullet_t* bullets, size_t bullet_count, float dt)
{
    const float frame_time = 1.0f / ENEMY_ANIM_FPS;

    for (size_t i = 0; i < size; i++)
    {
        // Movement
        e[i].pos.y += e[i].speed * dt;
        e[i].rec.x = e[i].pos.x;
        e[i].rec.y = e[i].pos.y;

        // Animation
        e[i].frame_timer += dt;
        while (e[i].frame_timer >= frame_time)
        {
            e[i].frame_timer -= frame_time;
            e[i].current_frame = (e[i].current_frame + 1) % ENEMY_FRAME_COUNT;
        }

        // Reset below screen
        if (e[i].pos.y >= GetScreenHeight())enemy_reset(e, size, i, texs, tex_count);
        e[i].is_visible = e[i].pos.y + e[i].rec.height > 0 && e[i].pos.y < GetScreenHeight();
        if (e[i].is_visible)
        {
            e[i].shoot_timer -= dt;
            if (e[i].shoot_timer <= 0.0f)
            {
                Vector2 muzzle = {e[i].pos.x + e[i].rec.width * 0.5f,
                                  e[i].pos.y + e[i].rec.height};
                ebullets_enable(bullets, bullet_count, muzzle);

                float t = (float)GetRandomValue(0, 1000) / 1000.0f;
                e[i].shoot_timer = ENEMY_SHOOT_MIN_DELAY+ t * (ENEMY_SHOOT_MAX_DELAY - ENEMY_SHOOT_MIN_DELAY);
            }
        }
    }
}
void enemies_draw(const enemy_t* e, size_t size, const Texture2D* texs)
{
    for (size_t i = 0; i < size; i++)
    {
        if (!e[i].is_visible) continue;

        Rectangle src = {
            e[i].current_frame * e[i].rec.width, 0.0f,
            e[i].rec.width, e[i].rec.height
        };
        Vector2 pos = {roundf(e[i].pos.x), roundf(e[i].pos.y)};
        DrawTextureRec(texs[e[i].tex_index], src, pos, WHITE);
    }
}