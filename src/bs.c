/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

int is_wall(room_manager_t *manager, int x, int y, game_t *game)
{
    int map_x = x / TILE_SIZE;
    int map_y = y / TILE_SIZE;

    return get_map_material(manager, map_y, map_x, game);
}

sfTexture *get_floor_tex_from_lev(game_t *game)
{
    if (game->level == REAL_WORLD)
        return game->all_text.hotel_floor;
    if (game->level == LEVEL_1)
        return game->all_text.level1_floor;
    if (game->level == POOL_ROOMS)
        return game->all_text.pool_floor;
    printf("ERROR\n");
    return NULL;
}

sfTexture *get_ceil_text_from_lev(game_t *game)
{
    if (game->level == REAL_WORLD)
        return game->all_text.hotel_ceil;
    if (game->level == LEVEL_1)
        return game->all_text.level1_ceiling;
    if (game->level == POOL_ROOMS)
        return game->all_text.pool_wall;
    printf("ERROR\n");
    return NULL;
}

void draw_floor_and_ceiling(sfRenderWindow *window, game_t *game)
{
    sfVector2u win = game->game_variable.size_window;
    sfVector2u floor_tex_size = sfTexture_getSize(get_floor_tex_from_lev(game));
    sfVector2u ceiling_tex_size = sfTexture_getSize(get_ceil_text_from_lev(game));
    float texture_scale = 1.0f; // Controls how large the texture appears
    
    for (unsigned int y = win.y / 2; y < win.y; y++) {
        sfVector2f raydirleft = {cos(game->player->angle - FOV/2), sin(game->player->angle - FOV/2)};
        sfVector2f raydirright = {cos(game->player->angle + FOV/2), sin(game->player->angle + FOV/2)};
        
        // Calculate distance to the floor for this row
        float row_distance = (win.y / 2.0) / (y - win.y / 2.0) * 0.0022 * win.y;
        
        // Calculate step size for the ray at this distance
        sfVector2f floor_step = {
            row_distance * (raydirright.x - raydirleft.x) / win.x,
            row_distance * (raydirright.y - raydirleft.y) / win.x
        };
        
        // Calculate starting position for the floor ray
        sfVector2f floor = {
            game->player->x / TILE_SIZE + row_distance * raydirleft.x,
            game->player->y / TILE_SIZE + row_distance * raydirleft.y
        };
        
        // Create vertex arrays for this row
        sfVertex vertices_floor[win.x * 2];
        sfVertex vertices_ceiling[win.x * 2];
        
        for (unsigned int x = 0; x < win.x; x++) {
            // Calculate absolute world position (not relative to player)
            int cell_x = (int)floor.x;
            int cell_y = (int)floor.y;
            
            // Calculate texture coordinates based on position within the cell
            // This creates a fixed grid effect
            float tx = (floor.x - cell_x) * floor_tex_size.x;
            float ty = (floor.y - cell_y) * floor_tex_size.y;
            
            // For better tunnel effect, scale the texture coordinates
            tx *= texture_scale;
            ty *= texture_scale;
            
            // Set floor vertices
            vertices_floor[x * 2].position = (sfVector2f){x, y};
            vertices_floor[x * 2].color = sfWhite;
            vertices_floor[x * 2].texCoords = (sfVector2f){tx, ty};
            
            vertices_floor[x * 2 + 1].position = (sfVector2f){x + 1, y};
            vertices_floor[x * 2 + 1].color = sfWhite;
            vertices_floor[x * 2 + 1].texCoords = (sfVector2f){tx + 1, ty};
            
            // Calculate ceiling y position (mirror of floor)
            int ceiling_y = win.y - y - 1;
            
            // Set ceiling vertices - using same texture coordinates for tunnel effect
            vertices_ceiling[x * 2].position = (sfVector2f){x, ceiling_y};
            vertices_ceiling[x * 2].color = sfWhite;
            vertices_ceiling[x * 2].texCoords = (sfVector2f){tx, ty};
            
            vertices_ceiling[x * 2 + 1].position = (sfVector2f){x + 1, ceiling_y};
            vertices_ceiling[x * 2 + 1].color = sfWhite;
            vertices_ceiling[x * 2 + 1].texCoords = (sfVector2f){tx + 1, ty};
            
            // Move to next position
            floor.x += floor_step.x;
            floor.y += floor_step.y;
        }

        sfRenderStates floor_states = {sfBlendAlpha, sfTransform_Identity, get_floor_tex_from_lev(game), NULL};
        if (game->level == REAL_WORLD)
            floor_states.texture = game->all_text.hotel_floor;
        sfRenderStates ceiling_states = {sfBlendAlpha, sfTransform_Identity, get_ceil_text_from_lev(game), NULL};
        
        sfRenderWindow_drawPrimitives(window, vertices_floor, win.x * 2, sfLines, &floor_states);
        sfRenderWindow_drawPrimitives(window, vertices_ceiling, win.x * 2, sfLines, &ceiling_states);
    }
}

static void calculate_columns(block_t *block, game_t *game, float *first_col, float *second_col)
{
    *first_col = floor(block->old_i *
        (game->game_variable.size_window.x / game->game_variable.size_window.x));
    *second_col = ceil(block->new_i *
        (game->game_variable.size_window.x / game->game_variable.size_window.x));
    if (block->old_i > 0) {
        *first_col -= 1;
    }
}

static void calculate_vertices(sfVector2u size, block_t *block, float first_col, float second_col,
    sfVector2f vertices[4])
{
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

sfTexture* get_texture_for_material(game_t *game, int material)
{
    switch (material) {
        case 1:
            if (game->level == LEVEL_1)
                return game->all_text.level1_wall_1;
            return game->all_text.pool_wall;
        case 2:
            return game->all_text.bookshelve;
        case 3:
            return game->all_text.hotel_wall_2;
        case 4:
            return game->all_text.hotel_wall_1;
        case 5:
            return game->all_text.elevator;
        default:
            return game->all_text.level1_wall_1;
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

static sfVertexArray* create_quad(sfVector2f vertices[4], block_t *block, game_t *game, int material)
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

void render_wall_convex(sfRenderWindow *window, block_t *block, int material, game_t *game)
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
    calculate_vertices(size, block, first_col, second_col, vertices);
    trapez = create_quad(vertices, block, game, material);
    sfRenderWindow_drawVertexArray(window, trapez, &states);
    sfVertexArray_destroy(trapez);
}

void try_move_player(game_t *game, player_t *player, float new_x, float new_y)
{
    if (!is_wall(game->room_manager, new_x, player->y, game))
        player->x = new_x;
    if (!is_wall(game->room_manager, player->x, new_y, game))
        player->y = new_y;
}

void update_player(game_t *game, player_t *player)
{
    int move_speed = 2;
    float rotation_speed = 0.03;
    float tmp_x;
    float tmp_y;

    if (game->is_in_pause == true)
        return;
    if (sfKeyboard_isKeyPressed(sfKeyZ) ||
    sfKeyboard_isKeyPressed(sfKeyUp)) {
        tmp_x = player->x + move_speed * cos(player->angle);
        tmp_y = player->y + move_speed * sin(player->angle);
        if (!is_wall(game->room_manager, tmp_x, tmp_y, game) || GOD_MODE) {
            player->x = tmp_x;
            player->y = tmp_y;
        }
        try_move_player(game, player, tmp_x, tmp_y);
    }
    if (sfKeyboard_isKeyPressed(sfKeyS) ||
    sfKeyboard_isKeyPressed(sfKeyDown)) {
        tmp_x = player->x - move_speed * cos(player->angle);
        tmp_y = player->y - move_speed * sin(player->angle);
        if (!is_wall(game->room_manager, tmp_x, tmp_y, game) || GOD_MODE) {
            player->x = tmp_x;
            player->y = tmp_y;
        }
        try_move_player(game, player, tmp_x, tmp_y);
    }
    if (sfKeyboard_isKeyPressed(sfKeyQ) ||
    sfKeyboard_isKeyPressed(sfKeyLeft))
        player->angle -= rotation_speed;
    else if (sfKeyboard_isKeyPressed(sfKeyD) ||
    sfKeyboard_isKeyPressed(sfKeyRight))
        player->angle += rotation_speed;
}
