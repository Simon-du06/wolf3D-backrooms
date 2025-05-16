/*
** EPITECH PROJECT, 2025
** enemies
** File description:
** contain what is needed to animate ennemies and display them
*/

#include "game.h"

void move_all_enemies(game_t *game)
{
    float length;
    float dx;
    float dy;
    float speed = 0.5f;
    float min_distance = 5.0f;
    float max_distance = 200.0f;

    if (game == NULL || game->info_level.enemies == NULL)
        return;
    for (enemy_t *e = game->info_level.enemies; e; e = e->next) {
        dx = game->player->x - e->position.x;
        dy = game->player->y - e->position.y;
        length = sqrtf(dx*dx + dy*dy);
        if (length > min_distance && length < max_distance) {
            dx /= length;
            dy /= length;
            e->position.x += dx * speed;
            e->position.y += dy * speed;
        }
    }
}
