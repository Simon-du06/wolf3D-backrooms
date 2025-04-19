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

float cast_single_ray(game_t *game, float ray_angle, int *material, int *side)
{
    float ray_dir[2];
    dda_params_t params;

    init_ray_direction(ray_angle, ray_dir);
    init_dda_params(game->player, ray_dir, &params);
    *material = perform_dda(game->room_manager, &params, side);
    return calculate_wall_distance(game->player, &params, *side,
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

static void render_shape_by_material(game_t *game, block_t *block,
    int color, int material)
{
    sfColor color1, color2;

    if (block->side1 == 0) {
        color1 = sfColor_fromRGB(color, color * 0.8, 0);
    } else {
        color1 = sfColor_fromRGB(color, color, 0);
    }
    if (block->side2 == 0) {
        color2 = sfColor_fromRGB(color, color * 0.8, 0);
    } else {
        color2 = sfColor_fromRGB(color, color, 0);
    }
    switch (material) {
        case 2:
            color1.r /= 2; color1.g /= 2; color1.b = color1.b / 4;
            color2.r /= 2; color2.g /= 2; color2.b = color2.b / 4;
            break;
        default:
            break;
    }
    
    render_wall_convex(game->game_variable.window, block, color1, color2, game);
}

static void init_block(block_t *block)
{
    block->distance1 = -1;
    block->distance2 = -1;
    block->old_i = 0;
    block->new_i = 0;
    block->ray_angle1 = -1;
    block->ray_angle2 = -1;
    block->wall_height1 = -1;
    block->wall_height2 = -1;
    block->side1 = -1;
    block->side2 = -1;
}

static int compare_two_pos(sfVector2f vector1, sfVector2f vector2)
{
    float dx = vector2.x - vector1.x;
    float dy = vector2.y - vector1.y;
    float distance = sqrt(dx * dx + dy * dy);

    if (distance <= 1)
        return 1;
    return 0;
}

static sfVector2f get_map_pos_from_vector(float ray_angle,
    float distance, player_t *player)
{
    float ray_vect[2] = {cos(ray_angle), sin(ray_angle)};
    
    return (sfVector2f) {player->x + ray_vect[0] * distance, player->y + ray_vect[1] * distance};
}

// int is_similar_angle(float angle1, float d1, float angle2, float d2)
// {
//     float tolerance = 1 * (M_PI / 180.0f);
//     float delta = fmodf(angle2 - angle1 + M_PI, 2 * M_PI) - M_PI;

//     if (fabsf(delta) <= tolerance && fabsf(d1 - d2) >= 1)
//         return 1;
//     return 0;
// }

static int check_if_same_block(block_t *block, float ray_angle, 
    float distance, int side, player_t *player_pos)
{
    float block_hit_x;
    float block_hit_y;
    float ray_hit_x;
    float ray_hit_y;
    int block_tile_x;
    int block_tile_y;
    int ray_tile_x;
    int ray_tile_y;

    if (block->side1 != side)
        return 0;
    block_hit_x = player_pos->x + cos(block->ray_angle1) * block->distance1;
    block_hit_y = player_pos->y + sin(block->ray_angle1) * block->distance1;
    ray_hit_x = player_pos->x + cos(ray_angle) * distance;
    ray_hit_y = player_pos->y + sin(ray_angle) * distance;
    block_tile_x = (int)(block_hit_x / TILE_SIZE);
    block_tile_y = (int)(block_hit_y / TILE_SIZE);
    ray_tile_x = (int)(ray_hit_x / TILE_SIZE);
    ray_tile_y = (int)(ray_hit_y / TILE_SIZE);
    if (side == 1) {
        if (block_tile_y == ray_tile_y && abs(block_tile_x - ray_tile_x) <= 1)
            return 1;
    }
    if (side == 0) {
        if (block_tile_x == ray_tile_x && abs(block_tile_y - ray_tile_y) <= 1)
            return 1;
    }
    return 0;
}

static int get_first_ray_and_last_ray_from_a_block(block_t *block,
    float ray_angle, float distance, int side, player_t *player_pos)
{
    if (block->distance1 == -1) {
        block->distance1 = distance;
        block->ray_angle1 = ray_angle;
        block->side1 = side;
        return 1;
    }
    if (check_if_same_block(block, ray_angle, distance, side, player_pos) == 1) {
        if (block->distance1 != distance) {
            block->distance2 = distance;
            block->ray_angle2 = ray_angle;
            block->side2 = side;
        }
        return 1;
    }
    return 0;
}

static float init_ray(game_t *game, float start_angle, int i, float increment_angle,
                     int *material, int *side)
{
    float ray_angle = fmod(start_angle + (i * increment_angle), 2 * M_PI);

    if (ray_angle < 0)
        ray_angle += 2 * M_PI;
    return cast_single_ray(game, ray_angle, material, side);
}

static void handle_first_ray(block_t *block, float distance, float ray_angle, int side,
                            int material, int *last_material, int i)
{
    block->distance1 = distance;
    block->ray_angle1 = ray_angle;
    block->side1 = side;
    block->new_i = i;
    *last_material = material;
}

static int update_current_block(block_t *block, float ray_angle, float distance,
                              int side, player_t *player, int material, int *last_material, int i)
{
    if (get_first_ray_and_last_ray_from_a_block(block, ray_angle, distance, side, player) == 1) {
        block->distance2 = distance;
        block->ray_angle2 = ray_angle;
        block->side2 = side;
        block->new_i = i;
        *last_material = material;
        return 1;
    }
    return 0;
}

static void render_block(game_t *game, block_t *block, int material)
{
    int color;

    if (block->distance1 != -1 && block->distance2 != -1) {
        calculate_wall_rendering(block->distance1, &block->wall_height1, &color, game);
        calculate_wall_rendering(block->distance2, &block->wall_height2, &color, game);
        render_shape_by_material(game, block, color, material);
    }
}

static void start_new_block(block_t *block, float distance, float ray_angle,
                          int side, int i, int material, int *last_material)
{
    block->distance1 = distance;
    block->ray_angle1 = ray_angle;
    block->side1 = side;
    block->distance2 = distance;
    block->ray_angle2 = ray_angle;
    block->side2 = side;
    block->old_i = i;
    block->new_i = i;
    *last_material = material;
}

static void finalize_last_block(game_t *game, block_t *block, int last_material)
{
    if (block->distance1 != -1) {
        if (block->distance2 == -1) {
            block->distance2 = block->distance1;
            block->ray_angle2 = block->ray_angle1;
            block->side2 = block->side1;
        }
        render_block(game, block, last_material);
    }
}

void cast_all_rays(game_t *game)
{
    float increment_angle = (FOV / NUM_RAYS);
    float start_angle = game->player->angle - (FOV / 2);
    block_t block;
    float ray_angle;
    float distance;
    int material;
    int side;
    int last_material = 0;

    init_block(&block);
    for (int i = 0; i < NUM_RAYS; i++) {
        ray_angle = fmod(start_angle + (i * increment_angle), 2 * M_PI);
        if (ray_angle < 0)
            ray_angle += 2 * M_PI;
        distance = cast_single_ray(game, ray_angle, &material, &side);
        if (i == 0) {
            handle_first_ray(&block, distance, ray_angle, side, material, &last_material, i);
            continue;
        }
        if (update_current_block(&block, ray_angle, distance, side, game->player, 
                                material, &last_material, i)) {
            continue;
        }
        render_block(game, &block, last_material);
        start_new_block(&block, distance, ray_angle, side, i, material, &last_material);
    }
    finalize_last_block(game, &block, last_material);
}