/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

int is_wall(room_manager_t *manager, int x, int y)
{
    int map_x = x / TILE_SIZE;
    int map_y = y / TILE_SIZE;

    return get_map_material(manager, map_y, map_x);
}

void draw_floor_and_ceiling(sfRenderWindow *window, game_t *game)
{
    sfRectangleShape *ceiling = sfRectangleShape_create();
    sfRectangleShape *floor = sfRectangleShape_create();
    sfVector2f size = {game->game_variable.size_window.x,
        game->game_variable.size_window.y / 2};

    sfRectangleShape_setFillColor(ceiling, sfColor_fromRGB(150, 150, 0));
    sfRectangleShape_setSize(ceiling, size);
    sfRectangleShape_setPosition(ceiling, (sfVector2f) {0, 0});
    sfRectangleShape_setFillColor(floor, sfColor_fromRGB(150, 150, 0));
    sfRectangleShape_setSize(floor, size);
    sfRectangleShape_setPosition(floor, (sfVector2f) {0, size.y});
    sfRenderWindow_drawRectangleShape(window, ceiling, NULL);
    sfRenderWindow_drawRectangleShape(window, floor, NULL);
    sfRectangleShape_destroy(ceiling);
    sfRectangleShape_destroy(floor);
}

// void render_wall_column(sfRenderWindow *window, int column, float wall_height,
//     sfColor color)
// {
//     sfVector2u size = sfRenderWindow_getSize(window);
//     float start_y = (size.y - wall_height) / 2;
//     sfRectangleShape *line = sfRectangleShape_create();
//     float column_width = size.x / NUM_RAYS;

//     sfRectangleShape_setPosition(line, (sfVector2f) {column, start_y});
//     sfRectangleShape_setSize(line, (sfVector2f){column_width, wall_height});
//     sfRectangleShape_setFillColor(line, color);
//     sfRenderWindow_drawRectangleShape(window, line, NULL);
//     sfRectangleShape_destroy(line);
// }
//i * (game->game_variable.size_window.x / NUM_RAYS)

static void calculate_columns(block_t *block, game_t *game, float *first_col, float *second_col)
{
    *first_col = floor(block->old_i * (game->game_variable.size_window.x / NUM_RAYS));
    *second_col = ceil(block->new_i * (game->game_variable.size_window.x / NUM_RAYS));
    if (block->old_i > 0) {
        *first_col -= 1;
    }
}

static void calculate_vertices(sfVector2u size, block_t *block, float first_col, float second_col,
    sfVector2f vertices[4])
{
    vertices[0] = (sfVector2f){first_col, (size.y + block->wall_height1) / 2};
    vertices[1] = (sfVector2f){second_col, (size.y + block->wall_height2) / 2};
    vertices[2] = (sfVector2f){second_col, ((size.y - block->wall_height2) / 2)};
    vertices[3] = (sfVector2f){first_col, ((size.y - block->wall_height1) / 2)};
}

static sfVertexArray* create_quad(sfVector2f vertices[4], sfColor color1, sfColor color2)
{
    sfVertexArray *trapez = sfVertexArray_create();
    sfVertex v1 = {.position = vertices[0], .color = sfWhite, .texCoords = {0, 0}};
    sfVertex v2 = {.position = vertices[1], .color = sfWhite, .texCoords = {512, 0}};
    sfVertex v3 = {.position = vertices[2], .color = sfWhite, .texCoords = {512, 512}};
    sfVertex v4 = {.position = vertices[3], .color = sfWhite, .texCoords = {0, 512}};

    sfVertexArray_append(trapez, v1);
    sfVertexArray_append(trapez, v2);
    sfVertexArray_append(trapez, v3);
    sfVertexArray_append(trapez, v4);
    sfVertexArray_setPrimitiveType(trapez, sfQuads);
    return trapez;
}

void render_wall_convex(sfRenderWindow *window, block_t *block, sfColor color1, sfColor color2, game_t *game)
{
    sfVector2u size;
    float first_col;
    float second_col;
    sfVector2f vertices[4];
    sfVertexArray *trapez;
    sfRenderStates states = {.blendMode = sfBlendAlpha,
        .transform = sfTransform_Identity, .texture = game->all_text.level1_wall_1};

    size = sfRenderWindow_getSize(window);
    calculate_columns(block, game, &first_col, &second_col);
    calculate_vertices(size, block, first_col, second_col, vertices);
    trapez = create_quad(vertices, color1, color2);
    sfRenderWindow_drawVertexArray(window, trapez, &states);
    sfVertexArray_destroy(trapez);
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
        create_screen_msg(game, "t'avance heinnn", 0.5);
        tmp_x = player->x + move_speed * cos(player->angle);
        tmp_y = player->y + move_speed * sin(player->angle);
        if (!is_wall(game->room_manager, tmp_x, tmp_y) || GOD_MODE) {
            player->x = tmp_x;
            player->y = tmp_y;
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyS) ||
    sfKeyboard_isKeyPressed(sfKeyDown)) {
        tmp_x = player->x - move_speed * cos(player->angle);
        tmp_y = player->y - move_speed * sin(player->angle);
        if (!is_wall(game->room_manager, tmp_x, tmp_y) || GOD_MODE) {
            player->x = tmp_x;
            player->y = tmp_y;
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyQ) ||
    sfKeyboard_isKeyPressed(sfKeyLeft))
        player->angle -= rotation_speed;
    else if (sfKeyboard_isKeyPressed(sfKeyD) ||
    sfKeyboard_isKeyPressed(sfKeyRight))
        player->angle += rotation_speed;
}
