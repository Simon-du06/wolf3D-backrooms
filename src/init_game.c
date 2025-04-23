/*
** EPITECH PROJECT, 2025
** init_game.c
** File description:
** game initialization functions
*/

#include "game.h"

void destroy_game(game_t *game)
{
    if (!game)
        return;
    destroy_room_manager(game->room_manager);
    destroy_all_ui_menus(game);
    free(game->player);
    sfRenderWindow_destroy(game->game_variable.window);
}

void init_player(player_t *player)
{
    player->x = 1000.5 * TILE_SIZE;
    player->y = 1000.5 * TILE_SIZE;
    player->angle = 0;
}
