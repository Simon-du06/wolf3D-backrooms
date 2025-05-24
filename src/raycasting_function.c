/*
** EPITECH PROJECT, 2025
** raycasting
** File description:
** contain raycasting calculations functions optimized with DDA
*/

#include "game.h"

static void check_ray1(dda_params_t *params, float *ray_dir, player_t *player)
{
    if (ray_dir[1] < 0) {
        params->step_y = -1;
        params->side_dist_y = ((player->y / TILE_SIZE) -
            params->map_y) * params->delta_dist_y;
    } else {
        params->step_y = 1;
        params->side_dist_y = (params->map_y + 1.0 -
            (player->y / TILE_SIZE)) * params->delta_dist_y;
    }
}

static void init_dda_params(player_t *player, float *ray_dir,
    dda_params_t *params)
{
    params->map_x = (int)(player->x / TILE_SIZE);
    params->map_y = (int)(player->y / TILE_SIZE);
    params->delta_dist_x = (ray_dir[0] == 0) ? 1e30 : fabs(1 / ray_dir[0]);
    params->delta_dist_y = (ray_dir[1] == 0) ? 1e30 : fabs(1 / ray_dir[1]);
    if (ray_dir[0] < 0) {
        params->step_x = -1;
        params->side_dist_x = ((player->x / TILE_SIZE) -
            params->map_x) * params->delta_dist_x;
    } else {
        params->step_x = 1;
        params->side_dist_x = (params->map_x + 1.0 -
            (player->x / TILE_SIZE)) * params->delta_dist_x;
    }
    check_ray1(params, ray_dir, player);
}

static void init_ray_direction(float ray_angle, float *ray_dir)
{
    ray_dir[0] = cos(ray_angle);
    ray_dir[1] = sin(ray_angle);
}

static void get_side(dda_params_t *params, int *side)
{
    if (params->side_dist_x < params->side_dist_y) {
        params->side_dist_x += params->delta_dist_x;
        params->map_x += params->step_x;
        *side = 0;
    } else {
        params->side_dist_y += params->delta_dist_y;
        params->map_y += params->step_y;
        *side = 1;
    }
}

static int perform_dda(room_manager_t *room_manager, dda_params_t *params,
    int *side, game_t *game)
{
    int hit = 0;
    int material_type = 0;

    while (hit == 0) {
        get_side(params, side);
        hit = is_wall(room_manager, params->map_x * TILE_SIZE,
            params->map_y * TILE_SIZE, game);
        if (hit) {
            material_type = get_map_material(room_manager, params->map_y,
                params->map_x, game);
        }
        if ((params->map_x < 0 || params->map_y < 0) ||
            (params->side_dist_x * TILE_SIZE > MAX_RAY_DISTANCE &&
                params->side_dist_y * TILE_SIZE > MAX_RAY_DISTANCE))
            break;
    }
    return material_type;
}

static float calculate_sprite_distance(player_t *player, dda_params_t *params,
    int side, float *ray_dir)
{
    float perp_wall_dist;
    float ray_angle = params->ray_angle;

    if (side == 0)
        perp_wall_dist = (params->map_x - player->x / TILE_SIZE +
            (1 - params->step_x) / 2) / ray_dir[0];
    else
        perp_wall_dist = (params->map_y - player->y / TILE_SIZE +
            (1 - params->step_y) / 2) / ray_dir[1];
    return perp_wall_dist * TILE_SIZE * cos(ray_angle - player->angle);
}

float cast_sprite_ray(game_t *game, float ray_angle, int *material)
{
    float ray_dir[2];
    dda_params_t params;
    int side;

    init_ray_direction(ray_angle, ray_dir);
    init_dda_params(game->player, ray_dir, &params);
    *material = perform_dda(game->room_manager, &params, &side, game);
    params.ray_angle = ray_angle;
    return calculate_sprite_distance(game->player, &params, side,
        ray_dir);
}

static float calculate_wall_distance(dda_params_t params, ray_info_t *ray_info,
    player_t *player, float ray_angle)
{
    float distance;
    float *ray_dir = ray_info->ray_dir;

    if (ray_info->side == 0)
        distance = ((params.map_x - player->x / TILE_SIZE +
            (1 - params.step_x) / 2) / ray_dir[0]) * TILE_SIZE;
    else
        distance = ((params.map_y - player->y / TILE_SIZE +
            (1 - params.step_y) / 2) / ray_dir[1]) * TILE_SIZE;
    if (ray_info->side == 0) {
        ray_info->hit_point.x = player->x + ray_dir[0] * distance;
        ray_info->hit_point.y = player->y + ray_dir[1] * distance;
        params.wall_y = fmodf(ray_info->hit_point.y, TILE_SIZE);
    } else {
        ray_info->hit_point.x = player->x + ray_dir[0] * distance;
        ray_info->hit_point.y = player->y + ray_dir[1] * distance;
        params.wall_x = fmodf(ray_info->hit_point.x, TILE_SIZE);
    }
    return distance * cos(ray_angle - player->angle);
}

float cast_single_ray(game_t *game, float ray_angle,
    int *material, ray_info_t *ray_info)
{
    player_t *player = game->player;
    float ray_dir[2] = {cos(ray_angle), sin(ray_angle)};
    dda_params_t params;

    ray_info->ray_dir = ray_dir;
    init_dda_params(player, ray_dir, &params);
    *material = perform_dda(game->room_manager, &params,
        &ray_info->side, game);
    ray_info->map_x = params.map_x;
    ray_info->map_y = params.map_y;
    return calculate_wall_distance(params, ray_info, player, ray_angle);
}
