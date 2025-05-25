/*
** EPITECH PROJECT, 2025
** raycasting
** File description:
** contain raycasting calculations functions optimized with DDA
*/

#include "game.h"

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
    int material)
{
    render_wall_convex(game->game_variable.window, block, material, game);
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

static int check_if_same_block(block_t *block, float distance,
    ray_info_t *ray_info)
{
    float angle_diff;

    if (block->side1 != ray_info->side)
        return 0;
    if (block->map_x1 != ray_info->map_x || block->map_y1 != ray_info->map_y)
        return 0;
    angle_diff = fabsf(block->ray_angle1 - ray_info->ray_angle);
    if (angle_diff > 0.02f)
        return 0;
    return 1;
}

static void render_block(game_t *game, block_t *block, int material)
{
    int color;

    if (block->distance1 != -1 && block->distance2 != -1) {
        calculate_wall_rendering(block->distance1, &block->wall_height1,
            &color, game);
        calculate_wall_rendering(block->distance2, &block->wall_height2,
            &color, game);
        render_shape_by_material(game, block, material);
    }
}

void start_new_block(block_t *block, game_t *game,
    ray_info_t *ray_info, float distance)
{
    block->old_i = ray_info->i;
    block->distance1 = distance;
    block->ray_angle1 = ray_info->ray_angle;
    block->side1 = ray_info->side;
    block->hit_point1 = ray_info->hit_point;
    block->map_x1 = ray_info->map_x;
    block->map_y1 = ray_info->map_y;
    block->perp_distance1 = distance * cos(ray_info->ray_angle -
        game->player->angle);
    block->wall_height1 = (PROJECTION_HEIGHT / block->perp_distance1)
    * PROJECTION_DIST;
}

void last_block(block_t *block, game_t *game,
    ray_info_t *ray_info, float distance)
{
    block->new_i = ray_info->i;
    block->distance2 = distance;
    block->ray_angle2 = ray_info->ray_angle;
    block->side2 = ray_info->side;
    block->hit_point2 = ray_info->hit_point;
    block->map_x2 = ray_info->map_x;
    block->map_y2 = ray_info->map_y;
    block->perp_distance2 = distance * cos(ray_info->ray_angle -
        game->player->angle);
    block->wall_height2 = (PROJECTION_HEIGHT / block->perp_distance2) *
    PROJECTION_DIST;
}

static float calculate_ray(game_t *game, ray_info_t *ray_info,
    int *material, block_t *block)
{
    float distance;

    ray_info->ray_angle = ray_info->start_angle + (ray_info->i *
        ray_info->increment_angle);
    if (ray_info->ray_angle < 0)
        ray_info->ray_angle += 2 * M_PI;
    if (ray_info->ray_angle >= 2 * M_PI)
        ray_info->ray_angle -= 2 * M_PI;
    distance = cast_single_ray(game, ray_info->ray_angle, material, ray_info);
    if (distance <= 30 &&
        ray_info->i == game->game_variable.size_window.x / 2) {
        game->info_level.what_block_looking.material = *material;
        game->info_level.what_block_looking.pos =
        VECT {block->map_x1, block->map_y1};
    }
    return distance;
}

void cast_ray(block_t *block, game_t *game,
    ray_info_t *ray_info, int *last_material)
{
    int material = 1;
    float distance = calculate_ray(game, ray_info, &material, block);

    if (ray_info->i == 0 || !check_if_same_block(block, distance,
        ray_info) || *last_material != material) {
        if (ray_info->i > 0) {
            render_block(game, block, *last_material);
        }
        start_new_block(block, game, ray_info, distance);
    }
    last_block(block, game, ray_info, distance);
    *last_material = material;
}

void cast_all_rays(game_t *game)
{
    float start_angle = game->player->angle - (FOV / 2.0f);
    float increment_angle = FOV / game->game_variable.size_window.x;
    block_t block;
    ray_info_t ray_info = {.start_angle = start_angle,
        .increment_angle = increment_angle, .side = 0, .material = 0};
    int material = 1;

    game->info_level.what_block_looking.material = 0;
    init_block(&block);
    for (unsigned int i = 0; i < game->game_variable.size_window.x; i++) {
        ray_info.i = i;
        cast_ray(&block, game, &ray_info, &material);
        if (i == game->game_variable.size_window.x / 2
            && block.distance2 < 50) {
            game->info_level.what_block_looking.material = material;
        }
    }
    render_block(game, &block, material);
    draw_enemy(game, ray_info.ray_angle, block.distance2);
}
