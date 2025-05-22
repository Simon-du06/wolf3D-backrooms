/*
** EPITECH PROJECT, 2025
** enemies
** File description:
** contain what is needed to animate ennemies and display them
*/

#include "game.h"

void try_move_enemy(game_t *game, enemy_t *enemy, float new_x, float new_y)
{
    if (!is_wall(game->room_manager, new_x, enemy->position.y, game))
        enemy->position.x = new_x;
    if (!is_wall(game->room_manager, enemy->position.x, new_y, game))
        enemy->position.y = new_y;
}

static void move_single_enemy(game_t *game, enemy_t *enemy)
{
    float dx = game->player->x - enemy->position.x;
    float dy = game->player->y - enemy->position.y;
    float length = sqrtf(dx * dx + dy * dy);
    float min_distance = 5.0f;
    float max_distance = 400.0f;
    sfVector2f potential_pos;

    if (length <= min_distance || length >= max_distance)
        return;
    dx /= length;
    dy /= length;
    potential_pos.x = enemy->position.x + dx * enemy->speed;
    potential_pos.y = enemy->position.y + dy * enemy->speed;
    if (!is_wall(game->room_manager, potential_pos.x, potential_pos.y, game)) {
        enemy->position.x = potential_pos.x;
        enemy->position.y = potential_pos.y;
    }
    try_move_enemy(game, enemy, potential_pos.x, potential_pos.y);
}

void move_all_enemies(game_t *game)
{
    if (game == NULL || game->info_level.enemies == NULL)
        return;
    for (enemy_t *e = game->info_level.enemies; e; e = e->next) {
        move_single_enemy(game, e);
    }
}
