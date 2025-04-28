/*
** EPITECH PROJECT, 2025
** init_game.c
** File description:
** game initialization functions
*/

#include "game.h"

void init_player(player_t *player)
{
    player->x = 1000.5 * TILE_SIZE;
    player->y = 1000.5 * TILE_SIZE;
    player->angle = 0;
}
