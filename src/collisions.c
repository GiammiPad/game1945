#include "collisions.h"
#include "raylib.h"

#define SCORE_PER_KILL 175
#define ENEMY_BULLET_DAMAGE 1
#define BODYSLAM_SCORE 85     
#define BODYSLAM_DAMAGE 3

void collisions_init(collisions_t* c,player_t* player, gui_t* gui,enemy_t* enemies
                    ,size_t enemy_count,const Texture2D* enemy_texs, size_t enemy_tex_count,pbullet_t* pbullets, size_t pbullet_count,ebullet_t* ebullets, size_t ebullet_count)
{
    c->player = player;
    c->gui = gui;
    c->enemies = enemies;
    c->enemy_count = enemy_count;
    c->enemy_texs = enemy_texs;
    c->enemy_tex_count = enemy_tex_count;
    c->pbullets = pbullets;
    c->pbullet_count = pbullet_count;
    c->ebullets = ebullets;
    c->ebullet_count = ebullet_count;
    c->game_over = false;
}

static void collisions_hit_player(collisions_t* c, int damage)
{
    player_t* p = c->player;

    p->current_hp -= damage;
    if (p->current_hp > 0) return;

    if (p->lives > 0)
    {
        p->lives--;
        p->current_hp = p->max_hp;      
    }
    else
    {
        player_destroy(p);              
        c->game_over = true;
    }
}

void collisions_update(collisions_t* c)
{
    if (c->game_over) return;

    // Player bullets vs enemies and vs enemy bullets
    for (size_t i = 0; i < c->pbullet_count; i++)
    {
        pbullet_t* pb = &c->pbullets[i];
        if (!pb->active) continue;

        for (size_t j = 0; j < c->enemy_count; j++)
        {
            enemy_t* en = &c->enemies[j];
            if (!en->is_visible) continue;

            if (CheckCollisionRecs(pb->rec, en->rec))
            {
                c->gui->score += SCORE_PER_KILL;
                enemy_reset(c->enemies, c->enemy_count, j, c->enemy_texs, c->enemy_tex_count);
                pb->active = false;
                break;
            }
        }
        if (!pb->active) continue;

        for (size_t k = 0; k < c->ebullet_count; k++)
        {
            ebullet_t* eb = &c->ebullets[k];
            if (!eb->active) continue;

            if (CheckCollisionRecs(pb->rec, eb->rec))
            {
                pb->active = false;
                eb->active = false;
                break;
            }
        }
    }

    // Enemies vs player
    for (size_t j = 0; j < c->enemy_count; j++)
    {
        enemy_t* en = &c->enemies[j];
        if (!en->is_visible) continue;

        if (CheckCollisionRecs(c->player->collider, en->rec))
        {
            c->gui->score += BODYSLAM_SCORE;
            enemy_reset(c->enemies, c->enemy_count, j, c->enemy_texs, c->enemy_tex_count);
            collisions_hit_player(c, BODYSLAM_DAMAGE);
            if (c->game_over) return;   
        }
    }

    // Enemy bullets vs player
    for (size_t k = 0; k < c->ebullet_count; k++)
    {
        ebullet_t* eb = &c->ebullets[k];
        if (!eb->active) continue;

        if (CheckCollisionRecs(eb->rec, c->player->collider))
        {
            eb->active = false;
            collisions_hit_player(c, ENEMY_BULLET_DAMAGE);
            if (c->game_over) return;
        }
    }
}
