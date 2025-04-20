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
    player_t *player = game->player;
    sfVector2u win = game->game_variable.size_window;
    sfVector2f direction = {cos(player->angle), sin(player->angle)};
    sfVector2f plane = {-direction.y, direction.x * FOV};
    sfVector2f position = {player->x / TILE_SIZE, player->y / TILE_SIZE};
    float camera_z = win.y * 0.5f;
    sfVertexArray_clear(game->all_text.floorpixel);
    sfVertexArray_clear(game->all_text.ceilpixel);
    sfVertexArray *floorpixel = game->all_text.floorpixel;
    sfVertexArray *ceilpixel = game->all_text.ceilpixel;
    for (int y = win.y / 2; y < win.y; y++) {
        sfVector2f raydirleft = {direction.x - plane.x, direction.y - plane.y};
        sfVector2f raydirright = {direction.x + plane.x, direction.y + plane.y};
        float rowdistance = camera_z / ((float)y - win.y / 2);
        sfVector2f floorstep = {
            (rowdistance * (raydirright.x - raydirleft.x)) / win.x,
            (rowdistance * (raydirright.y - raydirleft.y)) / win.x};
        sfVector2f floor = {
            (position.x + (rowdistance * raydirleft.x)),
            (position.y + (rowdistance * raydirleft.y))};
        for (int x = 0; x < win.x; x++) {
            sfVector2i cell = {(int)floor.x, (int)floor.y};
            sfVector2u textsize = sfTexture_getSize(game->all_text.level1_floor);
            sfVector2f textcoord = {(textsize.x * (floor.x - (float)cell.x)),
                (textsize.y * (floor.y - (float)cell.y))};
            sfVertexArray_append(floorpixel, (sfVertex){.position = {x, y}, .texCoords = textcoord, .color = sfWhite});
            floor.x += floorstep.x;
            floor.y += floorstep.y;
        }
        int ceiling_y = win.y - y - 1;
        rowdistance = camera_z / ((float)ceiling_y - win.y / 2);
        sfVector2f raydirleft_ceiling = {-direction.x + plane.x, -direction.y + plane.y};
        sfVector2f raydirright_ceiling = {-direction.x - plane.x, -direction.y - plane.y};
        floorstep.x = (rowdistance * (raydirright_ceiling.x - raydirleft_ceiling.x)) / win.x;
        floorstep.y = (rowdistance * (raydirright_ceiling.y - raydirleft_ceiling.y)) / win.x;
        sfVector2f ceiling = {
            (position.x + (rowdistance * raydirleft_ceiling.x)),
            (position.y + (rowdistance * raydirleft_ceiling.y))};
        for (int x = 0; x < win.x; x++) {
            sfVector2i cell = {(int)ceiling.x, (int)ceiling.y};
            sfVector2u textsize = sfTexture_getSize(game->all_text.level1_ceiling);
            sfVector2f textcoord;
            textcoord.x = (textsize.x * (ceiling.x - (float)cell.x));
            textcoord.y = (textsize.y * (ceiling.y - (float)cell.y));
            sfVertexArray_append(ceilpixel, (sfVertex){.position = {x, ceiling_y}, .texCoords = textcoord, .color = sfWhite});
            ceiling.x += floorstep.x;
            ceiling.y += floorstep.y;
        }
    }
    sfRenderStates stats1 = {.blendMode = sfBlendAlpha, .transform = sfTransform_Identity, .texture = game->all_text.level1_ceiling};
    sfRenderStates stats = {.blendMode = sfBlendAlpha, .transform = sfTransform_Identity, .texture = game->all_text.level1_floor};
    sfRenderWindow_drawVertexArray(window, floorpixel, &stats);
    sfRenderWindow_drawVertexArray(window, ceilpixel, &stats1);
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

static sfVertexArray* create_quad(sfVector2f vertices[4], block_t *block, game_t *game, int material)
{
    // float camerax = 0.5f * game->game_variable.size_window.y;
    // sfVector2f rayvect = {cos(block->ray_angle1), sin(block->ray_angle1)};
    // sfVector2f raypos = {game->player->x / TILE_SIZE, game->player->y / TILE_SIZE};
    // sfVector2u textsize = sfTexture_getSize(game->all_text.level1_wall_1);
    // float wallx = raypos.x + block->distance1 * rayvect.x;
    // wallx -= floor(wallx);
    // float textx = textsize.x * wallx;
    sfVertexArray *trapez = sfVertexArray_create();
    sfVertex v1 = {.position = vertices[0], .color = sfWhite, .texCoords = {0.0f, 512.0f}};
    sfVertex v2 = {.position = vertices[1], .color = sfWhite, .texCoords = {512.0f, 512.0f}};
    sfVertex v3 = {.position = vertices[2], .color = sfWhite, .texCoords = {512.0f, 0.0f}};
    sfVertex v4 = {.position = vertices[3], .color = sfWhite, .texCoords = {0.0f, 0.0f}};

    sfVertexArray_append(trapez, v1);
    sfVertexArray_append(trapez, v2);
    sfVertexArray_append(trapez, v3);
    sfVertexArray_append(trapez, v4);
    sfVertexArray_setPrimitiveType(trapez, sfQuads);
    return trapez;
}

void render_wall_convex(sfRenderWindow *window, block_t *block, int material, game_t *game)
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
    trapez = create_quad(vertices, block, game, material);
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
