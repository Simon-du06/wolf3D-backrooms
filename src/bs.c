/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

void init_player(player_t *player)                  // Initializes the player 's position and angle
{
    player->x = 1.5 * TILE_SIZE;
    player->y = 1.5 * TILE_SIZE;
    player->angle = 0;
}

int is_wall(int x, int y)
{
    int map_x = x / TILE_SIZE;
    int map_y = y / TILE_SIZE;

    if (map_x > MAP_WIDTH || map_x < 0 || map_y < 0|| map_y > MAP_HEIGHT)
        return -1;
    if (map[map_y][map_x] == 1)
        return 1;
    else
        return 0;
}

void draw_floor_and_ceiling(sfRenderWindow *window)
{
    sfRectangleShape *ceiling = sfRectangleShape_create();
    sfRectangleShape *floor = sfRectangleShape_create();
    sfVector2f size = {WINDOW_Y, WINDOW_X};

    sfRectangleShape_setFillColor(ceiling, sfBlue);
    sfRectangleShape_setSize(ceiling, size);
}
