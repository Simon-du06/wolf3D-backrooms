/*
** EPITECH PROJECT, 2025
** raycasting
** File description:
** contain raycasting calculations functions optimized with DDA
*/

#include "game.h"

static void init_ray_direction(float ray_angle, float *ray_dir_x, float *ray_dir_y)
{
    *ray_dir_x = cos(ray_angle);
    *ray_dir_y = sin(ray_angle);
}

static void init_dda_params(player_t *player, float ray_dir_x, float ray_dir_y,
    dda_params_t *params)
{
    params->map_x = (int)(player->x / TILE_SIZE);
    params->map_y = (int)(player->y / TILE_SIZE);
    params->delta_dist_x = (ray_dir_x == 0) ? 1e30 : fabs(1 / ray_dir_x);
    params->delta_dist_y = (ray_dir_y == 0) ? 1e30 : fabs(1 / ray_dir_y);
    if (ray_dir_x < 0) {
        params->step_x = -1;
        params->side_dist_x = ((player->x / TILE_SIZE) - params->map_x) * params->delta_dist_x;
    } else {
        params->step_x = 1;
        params->side_dist_x = (params->map_x + 1.0 - (player->x / TILE_SIZE)) * params->delta_dist_x;
    }
    if (ray_dir_y < 0) {
        params->step_y = -1;
        params->side_dist_y = ((player->y / TILE_SIZE) - params->map_y) * params->delta_dist_y;
    } else {
        params->step_y = 1;
        params->side_dist_y = (params->map_y + 1.0 - (player->y / TILE_SIZE)) * params->delta_dist_y;
    }
}

static int perform_dda(dda_params_t *params, int *side)
{
    int hit = 0;

    while (hit == 0) {
        if (params->side_dist_x < params->side_dist_y) {
            params->side_dist_x += params->delta_dist_x;
            params->map_x += params->step_x;
            *side = 0;
        } else {
            params->side_dist_y += params->delta_dist_y;
            params->map_y += params->step_y;
            *side = 1;
        }
        if (is_wall(params->map_x * TILE_SIZE, params->map_y * TILE_SIZE))
            hit = 1;
        if ((params->map_x < 0 || params->map_y < 0) ||
            (params->side_dist_x * TILE_SIZE > MAX_RAY_DISTANCE &&
                params->side_dist_y * TILE_SIZE > MAX_RAY_DISTANCE))
            break;
    }
    return hit;
}

static float calculate_wall_distance(player_t *player, dda_params_t *params, int side,
    float ray_dir_x, float ray_dir_y)
{
    float perp_wall_dist;

    if (side == 0)
        perp_wall_dist = (params->map_x - player->x / TILE_SIZE +
            (1 - params->step_x) / 2) / ray_dir_x;
    else
        perp_wall_dist = (params->map_y - player->y / TILE_SIZE +
            (1 - params->step_y) / 2) / ray_dir_y;
    return perp_wall_dist * TILE_SIZE;
}

float cast_single_ray(player_t *player, float ray_angle,
    sfRenderWindow *window)
{
    float ray_dir_x;
    float ray_dir_y;
    dda_params_t params;
    int side;

    init_ray_direction(ray_angle, &ray_dir_x, &ray_dir_y);
    init_dda_params(player, ray_dir_x, ray_dir_y, &params);
    perform_dda(&params, &side);
    return calculate_wall_distance(player, &params, side, ray_dir_x, ray_dir_y);
}

static void calculate_wall_rendering(float distance, float *wall_height, int *color)
{
    if (distance < 1.0f)
        distance = 1.0f;
    *wall_height = (WINDOW_X / distance) * TILE_SIZE;
    *color = 255 - (distance / 2 < 200 - 56 ? distance / 2 : 200 - 56);
    if (*color < 0)
        *color = 0;
}

void cast_all_rays(sfRenderWindow *window, player_t *player)
{
    float increment_angle = (FOV / NUM_RAYS);
    float start_angle = player->angle - (FOV / 2);
    float ray_angle;
    float wall_height;
    float distance;
    int color;

    for (int i = 0; i < NUM_RAYS; i++) {
        ray_angle = fmod(start_angle + (i * increment_angle), 2 * M_PI);
        if (ray_angle < 0)
            ray_angle += 2 * M_PI;
        distance = cast_single_ray(player, ray_angle, window);
        calculate_wall_rendering(distance, &wall_height, &color);
        render_wall_column(window, i * (WINDOW_X / NUM_RAYS), wall_height,
            sfColor_fromRGB(color, color, 0));
    }
}
