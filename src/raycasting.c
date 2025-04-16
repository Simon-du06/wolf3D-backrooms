/*
** EPITECH PROJECT, 2025
** raycasting
** File description:
** contain raycasting calculations functions
*/

#include "game.h"

float cast_single_ray(player_t *player, float ray_angle,
    sfRenderWindow *window)
{
    float current_x = player->x;
    float current_y = player->y;
    float distance = 0.0f;
    float step = 0.2;

    while (distance < MAX_RAY_DISTANCE) {
        if (is_wall(current_x, current_y))
            break;
        current_x += step * cos(ray_angle);
        current_y += step * sin(ray_angle);
        distance += step;
    }
    return distance * cos(player->angle - ray_angle);
}

void cast_all_rays(sfRenderWindow *window, player_t *player)
{
    float increment_angle = (FOV / NUM_RAYS);
    float angle = player->angle - (FOV / 2);
    float ray_angle;
    float wall_height;
    float distance;
    int color;

    for (int i = 0; i < NUM_RAYS; i++) {
        ray_angle = fmod(angle + (i * increment_angle), 2 * M_PI);
        distance = cast_single_ray(player, ray_angle, window);
        wall_height = (TILE_SIZE / distance) * (WINDOW_X / 2)*2;
        color = 255 - (distance / 2 < 200 - 56 ? distance / 2 : 200 - 56);
        render_wall_column(window, i * (WINDOW_X / NUM_RAYS), wall_height,
            sfColor_fromRGB(color, color, 0));
    }
}
