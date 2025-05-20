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
    
    if (!current || !pos)
        return 0;
    if (current->position.x == pos->x && current->position.y == pos->y) {
        game->info_level.enemies = current->next;
        sfSprite_destroy(current->sprite);
        sfTexture_destroy(current->texture);
        free(current);
        return 1;
    }
    return 0;
}

static void delete_enemy_in_list(game_t *game, sfVector2f *pos)
{
    enemy_t *current = game->info_level.enemies;
    enemy_t *prev = NULL;
    
    if (!current || !pos)
        return;
    prev = current;
    current = current->next;
    while (current) {
        if (current->position.x == pos->x && current->position.y == pos->y) {
            prev->next = current->next;
            sfSprite_destroy(current->sprite);
            //sfTexture_destroy(current->texture);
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

void damage_enemy(game_t *game)
{
    return;
}