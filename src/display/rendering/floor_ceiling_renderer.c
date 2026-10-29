/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Functions for rendering floor and ceiling
*/

#include "game.h"

static void init_floor_ceiling_params(game_t *game,
    floor_ceiling_params_t *params)
{
    params->win = game->game_variable.size_window;
    params->floor_tex_size = sfTexture_getSize(get_floor_tex_from_lev(game));
    params->ceiling_tex_size = sfTexture_getSize(get_ceil_text_from_lev(game));
    params->texture_scale = 1.0f;
}

static void calculate_ray_params(game_t *game, unsigned int y,
    floor_ceiling_params_t *params, ray_params_t *ray)
{
    ray->raydirleft.x = cos(game->player->angle - FOV / 2);
    ray->raydirleft.y = sin(game->player->angle - FOV / 2);
    ray->raydirright.x = cos(game->player->angle + FOV / 2);
    ray->raydirright.y = sin(game->player->angle + FOV / 2);
    ray->row_distance = (params->win.y / 2.0) / (y - params->win.y / 2.0)
        * 0.0022 * params->win.y;
    ray->floor_step.x = ray->row_distance *
    (ray->raydirright.x - ray->raydirleft.x) / params->win.x;
    ray->floor_step.y = ray->row_distance *
    (ray->raydirright.y - ray->raydirleft.y) / params->win.x;
    ray->floor.x = game->player->x / TILE_SIZE
    + ray->row_distance * ray->raydirleft.x;
    ray->floor.y = game->player->y / TILE_SIZE
    + ray->row_distance * ray->raydirleft.y;
}

static void set_vertex(sfVertex *vertex, sfVector2f position,
    sfVector2f tex_coords)
{
    vertex->position = position;
    vertex->color = sfWhite;
    vertex->texCoords = tex_coords;
}

static void calculate_tex_coords(ray_params_t *ray,
    floor_ceiling_params_t *params, float *tx, float *ty)
{
    int cell_x = (int)ray->floor.x;
    int cell_y = (int)ray->floor.y;

    *tx = (ray->floor.x - cell_x) * params->floor_tex_size.x;
    *ty = (ray->floor.y - cell_y) * params->floor_tex_size.y;
    *tx *= params->texture_scale;
    *ty *= params->texture_scale;
}

static void set_floor_ceiling_vertices(fc_params_t p,
    vertex_arrays_t *vertices, floor_ceiling_params_t *params)
{
    int ceiling_y = params->win.y - p.y - 1;
    unsigned int x = p.x;
    unsigned int y = p.y;
    float tx = p.tx;
    float ty = p.ty;

    set_vertex(&vertices->floor[x * 2],
        (sfVector2f){x, y}, (sfVector2f){tx, ty});
    set_vertex(&vertices->floor[x * 2 + 1],
        (sfVector2f){x + 1, y}, (sfVector2f){tx + 1, ty});
    set_vertex(&vertices->ceiling[x * 2],
        (sfVector2f){x, ceiling_y}, (sfVector2f){tx, ty});
    set_vertex(&vertices->ceiling[x * 2 + 1],
        (sfVector2f){x + 1, ceiling_y}, (sfVector2f){tx + 1, ty});
}

static void render_floor_ceiling_row(sfRenderWindow *window, game_t *game,
    vertex_arrays_t *vertices, floor_ceiling_params_t *params)
{
    sfRenderStates floor_states = sfRenderStates_default;
    sfRenderStates ceiling_states = sfRenderStates_default;

    floor_states.coordinateType = sfCoordinateTypePixels;
    floor_states.texture = get_floor_tex_from_lev(game);
    ceiling_states.coordinateType = sfCoordinateTypePixels;
    ceiling_states.texture = get_ceil_text_from_lev(game);
    if (game->level == REAL_WORLD)
        floor_states.texture = game->all_text.hotel_floor;
    sfRenderWindow_drawPrimitives(window, vertices->floor,
        params->win.x * 2, sfLines, &floor_states);
    sfRenderWindow_drawPrimitives(window, vertices->ceiling,
        params->win.x * 2, sfLines, &ceiling_states);
}

static void draw_floor_and_ceiling_normal(sfRenderWindow *window, game_t *game)
{
    floor_ceiling_params_t params;
    ray_params_t ray;
    vertex_arrays_t vertices;
    sfVertex vertices_floor[game->game_variable.size_window.x * 2];
    sfVertex vertices_ceiling[game->game_variable.size_window.x * 2];
    fc_params_t p;

    init_floor_ceiling_params(game, &params);
    for (p.y = params.win.y / 2; p.y < params.win.y; (p.y)++) {
        calculate_ray_params(game, p.y, &params, &ray);
        vertices.floor = vertices_floor;
        vertices.ceiling = vertices_ceiling;
        for (p.x = 0; p.x < params.win.x; (p.x)++) {
            calculate_tex_coords(&ray, &params, &p.tx, &p.ty);
            set_floor_ceiling_vertices(p, &vertices, &params);
            ray.floor.x += ray.floor_step.x;
            ray.floor.y += ray.floor_step.y;
        }
        render_floor_ceiling_row(window, game, &vertices, &params);
    }
}

void draw_floor_and_ceiling(sfRenderWindow *window, game_t *game)
{
    int use_shaders = 1;

    if (!use_shaders) {
        draw_floor_and_ceiling_normal(window, game);
    } else {
        draw_floor_and_ceiling_shader(window, game);
    }
}
