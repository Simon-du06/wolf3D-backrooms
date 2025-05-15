/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Functions for wall detection and collision
*/

#include "game.h"

int is_wall(room_manager_t *manager, int x, int y, game_t *game)
{
    int map_x = x / TILE_SIZE;
    int map_y = y / TILE_SIZE;

    return get_map_material(manager, map_y, map_x, game);
}
