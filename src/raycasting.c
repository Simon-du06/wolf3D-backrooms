/*
** EPITECH PROJECT, 2025
** raycasting
** File description:
** contain raycasting calculations functions optimized with DDA
*/

#include "game.h"

static void init_ray_direction(float ray_angle, float *ray_dir)
{
    ray_dir[0] = cos(ray_angle);
    ray_dir[1] = sin(ray_angle);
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

static int perform_dda(room_manager_t *room_manager, dda_params_t *params,
    int *side)
{
    int hit = 0;
    int material_type = 0;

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
        hit = is_wall(room_manager, params->map_x * TILE_SIZE,
            params->map_y * TILE_SIZE);
        if (hit) {
            material_type =
                get_map_material(room_manager, params->map_y, params->map_x);
        }
        if ((params->map_x < 0 || params->map_y < 0) ||
            (params->side_dist_x * TILE_SIZE > MAX_RAY_DISTANCE &&
                params->side_dist_y * TILE_SIZE > MAX_RAY_DISTANCE))
            break;
    }
    return material_type;
}

float calculate_wall_distance(player_t *player, dda_params_t *params, int side,
    float *ray_dir, float ray_angle)
{
    float perp_wall_dist;

    if (side == 0)
        perp_wall_dist = (params->map_x - player->x / TILE_SIZE +
            (1 - params->step_x) / 2) / ray_dir[0];
    else
        perp_wall_dist = (params->map_y - player->y / TILE_SIZE +
            (1 - params->step_y) / 2) / ray_dir[1];
    return perp_wall_dist * TILE_SIZE * cos(ray_angle - player->angle);
}

float cast_single_ray(game_t *game, float ray_angle, int *material)
{
    float ray_dir[2];
    dda_params_t params;
    int side;

    init_ray_direction(ray_angle, ray_dir);
    init_dda_params(game->player, ray_dir, &params);
    *material = perform_dda(game->room_manager, &params, &side);
    return calculate_wall_distance(game->player, &params, side,
        ray_dir, ray_angle);
}

static void calculate_wall_rendering(float distance, float *wall_height,
    int *color, game_t *game)
{
    if (distance < 1.0f)
        distance = 1.0f;
    *wall_height = (game->game_variable.size_window.x / distance) * TILE_SIZE;
    *color = 255 - (distance / 8 < 200 - 56 ? distance / 8 : 200 - 56);
    if (*color < 0)
        *color = 0;
}

static void render_column_by_material(game_t *game, int x, float wall_height,
    int color, int material)
{
    switch (material) {
        case 2:
            render_wall_column(game->game_variable.window, x, wall_height,
                sfColor_fromRGB(color / 2, color / 2, color / 4));
            break;
        default:
            render_wall_column(game->game_variable.window, x, wall_height,
                sfColor_fromRGB(color, color, 0));
            break;
    }
}

void cast_all_rays(game_t *game)
{
    float increment_angle = (FOV / NUM_RAYS);
    float start_angle = game->player->angle - (FOV / 2);
    float ray_angle;
    float wall_height;
    float distance;
    int color;
    int material;

    for (int i = 0; i < NUM_RAYS; i++) {
        ray_angle = fmod(start_angle + (i * increment_angle), 2 * M_PI);
        if (ray_angle < 0)
            ray_angle += 2 * M_PI;
        distance = cast_single_ray(game, ray_angle, &material);
        calculate_wall_rendering(distance, &wall_height, &color, game);
        render_column_by_material(game, i * (game->game_variable.size_window.x / NUM_RAYS), wall_height,
        color, material);
        draw_enemy(game, ray_angle, distance, i);
    }
}

bool is_visible(game_t *game, enemy_t *e, int i)
{
    float dx = e->position.x - game->player->x;
    float dy = e->position.y - game->player->y;
    int material;
    float angle_to_enemy = atan2f(dy, dx);
    float dist_to_enemy = sqrtf(dx * dx + dy * dy);
    float dist_to_wall = cast_single_ray(game, angle_to_enemy, &material);
    float screen_x = (((angle_to_enemy - game->player->angle) + (FOV / 2)) / FOV) * WINDOW_X;

    if (dist_to_enemy < dist_to_wall) {
        sfSprite_setScale(e->sprite, VECT {e->scale.x / dist_to_enemy, e->scale.y / dist_to_enemy});
        sfSprite_setPosition(e->sprite, VECT {screen_x, WINDOW_Y / 2});
        return true;
    } else
        return false;
}
