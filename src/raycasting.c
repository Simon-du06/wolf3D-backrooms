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

static void get_side(dda_params_t *params, int *side,
    room_manager_t *room_manager)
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
        get_side(params, side, room_manager);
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

float calculate_wall_distance(dda_params_t params, ray_info_t *ray_info,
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
    float distance;

    ray_info->ray_dir = ray_dir;
    init_dda_params(player, ray_dir, &params);
    *material = perform_dda(game->room_manager, &params,
        &ray_info->side, game);
    ray_info->map_x = params.map_x;
    ray_info->map_y = params.map_y;
    return calculate_wall_distance(params, ray_info, player, ray_angle);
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
    player_t *player, ray_info_t *ray_info)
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
        render_shape_by_material(game, block, color, material);
    }
}

static void finalize_last_block(game_t *game, block_t *block,
    int last_material)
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
        game->info_level.what_block_looking.material = material;
        game->info_level.what_block_looking.pos =
        VECT {block->map_x2, block->map_y2};
    }
    return distance;
}

void cast_ray(block_t *block, game_t *game,
    ray_info_t *ray_info, int *last_material)
{
    int material = 1;
    float distance = calculate_ray(game, ray_info, &material, block);

    if (ray_info->i == 0 || !check_if_same_block(block, distance,
        game->player, ray_info) || *last_material != material) {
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
    for (int i = 0; i < game->game_variable.size_window.x; i++) {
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

float calculate_sprite_distance(player_t *player, dda_params_t *params,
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

static float coef_win(game_t *game)
{
    int x = game->game_variable.size_window.y;

    return 0.002083 * x - 0.25;
}

bool is_visible(game_t *game, enemy_t *e)
{
    float dx = e->position.x - game->player->x;
    float dy = e->position.y - game->player->y;
    int material;
    float angle_to_enemy = atan2f(dy, dx);
    float dist_to_enemy = sqrtf(dx * dx + dy * dy);
    float dist_to_wall = cast_sprite_ray(game,
        angle_to_enemy, &material);

    if (dist_to_enemy <= 30 && game->is_attacking) {
        create_and_add_event(game, (void *)&e->position, 0.0f,
        EVENT_DEL_ENEMY);
        update_score(game, e);
    }
    if (dist_to_enemy < dist_to_wall) {
        sfSprite_setScale(e->sprite,
            VECT {(e->scale.x / dist_to_enemy) * coef_win(game),
            (e->scale.y / dist_to_enemy) * coef_win(game)});
        set_sprite_x(game, e, angle_to_enemy);
        return true;
    } else
        return false;
}
