/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

void init_player(player_t *player)
{
    player->x = 1.5 * TILE_SIZE;
    player->y = 1.5 * TILE_SIZE;
    player->angle = 0;
}

int is_wall(int x, int y)
{
    int map_x = x / TILE_SIZE;
    int map_y = y / TILE_SIZE;

    if (map_x >= MAP_WIDTH || map_x < 0 || map_y < 0 || map_y >= MAP_HEIGHT)
        return -1;
    if (get_map_coo(map_y, map_x) == 1)
        return 1;
    else
        return 0;
}

void draw_floor_and_ceiling(sfRenderWindow *window)
{
    sfRectangleShape *ceiling = sfRectangleShape_create();
    sfRectangleShape *floor = sfRectangleShape_create();
    sfVector2f size = {WINDOW_X, WINDOW_Y / 2};

    sfRectangleShape_setFillColor(ceiling, sfColor_fromRGB(56*2, 56*2, 0));
    sfRectangleShape_setSize(ceiling, size);
    sfRectangleShape_setPosition(ceiling, (sfVector2f) {0, 0});
    sfRectangleShape_setFillColor(floor, sfColor_fromRGB(56*2, 56*2, 0));
    sfRectangleShape_setSize(floor, size);
    sfRectangleShape_setPosition(floor, (sfVector2f) {0, size.y});
    sfRenderWindow_drawRectangleShape(window, ceiling, NULL);
    sfRenderWindow_drawRectangleShape(window, floor, NULL);
    sfRectangleShape_destroy(ceiling);
    sfRectangleShape_destroy(floor);
}

void render_wall_column(sfRenderWindow *window, int column, float wall_height,
    sfColor color)
{
    float start_y = (WINDOW_Y - wall_height) / 2;
    sfRectangleShape *line = sfRectangleShape_create();
    float column_width = WINDOW_X / NUM_RAYS;

    sfRectangleShape_setPosition(line, (sfVector2f) {column, start_y});
    sfRectangleShape_setSize(line, (sfVector2f){column_width, wall_height});
    sfRectangleShape_setFillColor(line, color);
    sfRenderWindow_drawRectangleShape(window, line, NULL);
    sfRectangleShape_destroy(line);
}

void update_player(player_t *player)
{
    int move_speed = 2;
    float rotation_speed = 0.03;
    float tmp_x;
    float tmp_y;

    if (sfKeyboard_isKeyPressed(sfKeyZ) || 
    sfKeyboard_isKeyPressed(sfKeyUp)) {
        tmp_x = player->x + move_speed * cos(player->angle);
        tmp_y = player->y + move_speed * sin(player->angle);
        if (!is_wall(tmp_x, tmp_y)) {
            player->x = tmp_x;
            player->y = tmp_y;
        }
    } else if (sfKeyboard_isKeyPressed(sfKeyS) ||
    sfKeyboard_isKeyPressed(sfKeyDown)) {
        tmp_x = player->x - move_speed * cos(player->angle);
        tmp_y = player->y - move_speed * sin(player->angle);
        if (!is_wall(tmp_x, tmp_y)) {
            player->x = tmp_x;
            player->y = tmp_y;
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyQ) ||
    sfKeyboard_isKeyPressed(sfKeyLeft))
        player->angle -= rotation_speed;
    else if (sfKeyboard_isKeyPressed(sfKeyD) || 
    sfKeyboard_isKeyPressed(sfKeyRight))
        player->angle += rotation_speed;
}
