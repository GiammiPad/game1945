#ifndef ENEMIES_H
#define ENEMIES_H

#include "enemy-bullets.h"
#include "raylib.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct enemy
{
    Vector2 pos;
    Rectangle rec;
    float speed;
    float min_speed;
    float max_speed;
    int tex_index;        
    int current_frame;
    float frame_timer;
    bool is_visible;
    float shoot_timer;
} enemy_t;

void enemies_init(enemy_t* e, size_t size, const Texture2D* texs, size_t tex_count,float min_speed, float max_speed);
void enemies_update(enemy_t* e, size_t size, const Texture2D* texs, size_t tex_count,ebullet_t* bullets, size_t bullet_count, float dt);
void enemies_draw(const enemy_t* e, size_t size, const Texture2D* texs);
void enemy_reset(enemy_t* e, size_t size, size_t self,const Texture2D* texs, size_t tex_count);
#endif //ENEMIES_H
