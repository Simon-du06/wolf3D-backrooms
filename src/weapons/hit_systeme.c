/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

static int delete_head_enemy(game_t *game, sfVector2f *pos)
{
    enemy_t *current = game->info_level.enemies;
    float tolerance = 1.0f;

    if (!current || !pos)
        return 0;
    if (fabs(current->position.x - pos->x) < tolerance &&
        fabs(current->position.y - pos->y) < tolerance) {
        game->info_level.enemies = current->next;
        sfSprite_destroy(current->sprite);
        free(current);
        return 1;
    }
    return 0;
}

static void delete_enemy_in_list(game_t *game, sfVector2f *pos)
{
    enemy_t *current = game->info_level.enemies;
    enemy_t *prev = NULL;
    float tolerance = 1.0f;

    if (!current || !pos)
        return;
    prev = current;
    current = current->next;
    while (current) {
        if (fabs(current->position.x - pos->x) < tolerance &&
            fabs(current->position.y - pos->y) < tolerance) {
            prev->next = current->next;
            sfSprite_destroy(current->sprite);
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void delete_enemy(game_t *game, sfVector2f *pos)
{
    if (delete_head_enemy(game, pos))
        return;
    delete_enemy_in_list(game, pos);
}
