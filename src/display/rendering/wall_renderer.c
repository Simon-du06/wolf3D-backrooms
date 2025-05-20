/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Functions for rendering walls
*/

#include "game.h"

static void calculate_columns(block_t *block, game_t *game,
    float *first_col, float *second_col)
{
    *first_col = floor(block->old_i *(game->game_variable.size_window.x
        / game->game_variable.size_window.x));
    *second_col = ceil(block->new_i * (game->game_variable.size_window.x
        / game->game_variable.size_window.x));
    if (block->old_i > 0) {
        *first_col -= 1;
    }
}

static void calculate_vertices(sfVector2u size, block_t *block,
    float *col, sfVector2f vertices[4])
{
    float first_col = col[0];
    float second_col = col[1];

    vertices[0] = (sfVector2f){first_col, (size.y + block->wall_height1) / 2};
    vertices[1] = (sfVector2f){second_col, (size.y + block->wall_height2) / 2};
    vertices[2] = (sfVector2f){second_col,
        ((size.y - block->wall_height2) / 2)};
    vertices[3] = (sfVector2f){first_col,
        ((size.y - block->wall_height1) / 2)};
}

static void calculate_texture_coords(block_t *block, game_t *game)
{
    if (block->side1 == 0) {
        block->tex_u1 = fmodf(block->hit_point1.y, TILE_SIZE) / TILE_SIZE;
        block->tex_u2 = fmodf(block->hit_point2.y, TILE_SIZE) / TILE_SIZE;
    } else {
        block->tex_u1 = fmodf(block->hit_point1.x, TILE_SIZE) / TILE_SIZE;
        block->tex_u2 = fmodf(block->hit_point2.x, TILE_SIZE) / TILE_SIZE;
    }
    if (block->side1 == 0 && cos(block->ray_angle1) < 0) {
        block->tex_u1 = 1.0f - block->tex_u1;
        block->tex_u2 = 1.0f - block->tex_u2;
    }
    if (block->side1 == 1 && sin(block->ray_angle1) < 0) {
        block->tex_u1 = 1.0f - block->tex_u1;
        block->tex_u2 = 1.0f - block->tex_u2;
    }
}

static void init_vertex(sfVertex *v1, sfVertex *v2,
    block_t *block, sfVector2u texture_size)
{
    (*v1).texCoords = (sfVector2f){block->tex_u1 * texture_size.x,
        texture_size.y};
    (*v2).texCoords = (sfVector2f){block->tex_u2 * texture_size.x,
        texture_size.y};
}

static sfVertexArray *create_quad(sfVector2f vertices[4], block_t *block,
    game_t *game, int material)
{
    sfTexture *texture = get_texture_for_material(game, material);
    sfVector2u texture_size = sfTexture_getSize(texture);
    sfVertexArray *quad = sfVertexArray_create();
    sfVertex v1 = {.position = vertices[0], .color = sfWhite};
    sfVertex v2 = {.position = vertices[1], .color = sfWhite};
    sfVertex v3 = {.position = vertices[2], .color = sfWhite};
    sfVertex v4 = {.position = vertices[3], .color = sfWhite};

    calculate_texture_coords(block, game);
    sfVertexArray_setPrimitiveType(quad, sfQuads);
    init_vertex(&v1, &v2, block, texture_size);
    v3.texCoords = (sfVector2f){block->tex_u2 * texture_size.x, 0};
    v4.texCoords = (sfVector2f){block->tex_u1 * texture_size.x, 0};
    sfVertexArray_append(quad, v4);
    sfVertexArray_append(quad, v3);
    sfVertexArray_append(quad, v2);
    sfVertexArray_append(quad, v1);
    return quad;
}

void render_wall_convex(sfRenderWindow *window, block_t *block,
    int material, game_t *game)
{
    sfTexture *texture = get_texture_for_material(game, material);
    sfVector2u size;
    float first_col;
    float second_col;
    sfVector2f vertices[4];
    sfVertexArray *trapez;
    sfRenderStates states = {.blendMode = sfBlendAlpha,
        .transform = sfTransform_Identity,
        .texture = texture};

    size = sfRenderWindow_getSize(window);
    calculate_columns(block, game, &first_col, &second_col);
    calculate_vertices(size, block, (float[2]){first_col, second_col},
    vertices);
    trapez = create_quad(vertices, block, game, material);
    sfRenderWindow_drawVertexArray(window, trapez, &states);
    sfVertexArray_destroy(trapez);
}
