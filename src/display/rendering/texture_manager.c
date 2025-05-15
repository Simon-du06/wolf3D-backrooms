/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Functions for managing game textures
*/

#include "game.h"

sfTexture *get_floor_tex_from_lev(game_t *game)
{
    if (game->level == REAL_WORLD)
        return game->all_text.hotel_floor;
    if (game->level == LEVEL_1)
        return game->all_text.level1_floor;
    if (game->level == POOL_ROOMS)
        return game->all_text.pool_floor;
    printf("ERROR\n");
    return NULL;
}

sfTexture *get_ceil_text_from_lev(game_t *game)
{
    if (game->level == REAL_WORLD)
        return game->all_text.hotel_ceil;
    if (game->level == LEVEL_1)
        return game->all_text.level1_ceiling;
    if (game->level == POOL_ROOMS)
        return game->all_text.pool_wall;
    printf("ERROR\n");
    return NULL;
}

sfTexture *get_texture_for_material(game_t *game, int material)
{
    switch (material) {
        case 1:
            if (game->level == LEVEL_1)
                return game->all_text.level1_wall_1;
            return game->all_text.pool_wall;
        case 2:
            return game->all_text.bookshelve;
        case 3:
            return game->all_text.hotel_wall_2;
        case 4:
            return game->all_text.hotel_wall_1;
        case 5:
            return game->all_text.elevator;
        default:
            return game->all_text.level1_wall_1;
    }
}
