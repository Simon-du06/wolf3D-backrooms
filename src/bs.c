// /*
// ** EPITECH PROJECT, 2025
// ** bootstrap
// ** File description:
// ** contain all function requested in bootstrap, we'll split it later
// */

// #include "game.h"

// int is_wall(room_manager_t *manager, int x, int y)
// {
//     int map_x = x / TILE_SIZE;
//     int map_y = y / TILE_SIZE;

//     return get_map_material(manager, map_y, map_x);
// }

// /*
// #include "game.h"

// void render_floor_ceiling(sfRenderWindow *window, player_t *player, sfTexture *floor_texture, sfTexture *ceiling_texture)
// {
//     int screen_width = 1920;
//     int screen_height = 1080;
//     float fov = M_PI / 3; // 60 degrees

//     // Pre-calculate texture dimensions
//     sfVector2u floor_tex_size = sfTexture_getSize(floor_texture);
//     sfVector2u ceiling_tex_size = sfTexture_getSize(ceiling_texture);

//     // For each horizontal line on the screen from the middle down for floor
//     for (int y = screen_height / 2; y < screen_height; y++) {
//         // Ray direction for leftmost ray (x = 0) and rightmost ray (x = screen_width)
//         float ray_dir_x0 = cos(player->direction - fov/2);
//         float ray_dir_y0 = sin(player->direction - fov/2);
//         float ray_dir_x1 = cos(player->direction + fov/2);
//         float ray_dir_y1 = sin(player->direction + fov/2);

//         // Calculate the real world distance from the player to the floor for the current row
//         float row_distance = (screen_height / 2.0) / (y - screen_height / 2.0);
        
//         // Calculate the real world step vector for this row
//         float floor_step_x = row_distance * (ray_dir_x1 - ray_dir_x0) / screen_width;
//         float floor_step_y = row_distance * (ray_dir_y1 - ray_dir_y0) / screen_width;

//         // Starting position
//         float floor_x = player->position.x / 32.0 + row_distance * ray_dir_x0;
//         float floor_y = player->position.y / 32.0 + row_distance * ray_dir_y0;

//         sfVertex vertices_floor[screen_width * 2];
//         sfVertex vertices_ceiling[screen_width * 2];

//         for (int x = 0; x < screen_width; x++) {
//             // Get the texture coordinates
//             int tx = (int)(floor_x * floor_tex_size.x) % floor_tex_size.x;
//             int ty = (int)(floor_y * floor_tex_size.y) % floor_tex_size.y;

//             // Floor
//             vertices_floor[x * 2].position = (sfVector2f){x, y};
//             vertices_floor[x * 2].color = sfWhite;
//             vertices_floor[x * 2].texCoords = (sfVector2f){tx, ty};
            
//             vertices_floor[x * 2 + 1].position = (sfVector2f){x + 1, y};
//             vertices_floor[x * 2 + 1].color = sfWhite;
//             vertices_floor[x * 2 + 1].texCoords = (sfVector2f){tx + 1, ty};

//             // Ceiling (screen_height - y - 1 is the equivalent pixel on the ceiling)
//             int ceiling_y = screen_height - y - 1;
//             vertices_ceiling[x * 2].position = (sfVector2f){x, ceiling_y};
//             vertices_ceiling[x * 2].color = sfWhite;
//             vertices_ceiling[x * 2].texCoords = (sfVector2f){tx, ty};
            
//             vertices_ceiling[x * 2 + 1].position = (sfVector2f){x + 1, ceiling_y};
//             vertices_ceiling[x * 2 + 1].color = sfWhite;
//             vertices_ceiling[x * 2 + 1].texCoords = (sfVector2f){tx + 1, ty};

//             // Advance to next position
//             floor_x += floor_step_x;
//             floor_y += floor_step_y;
//         }

//         sfRenderStates floor_states = {sfBlendAlpha, sfTransform_Identity, floor_texture, NULL};
//         sfRenderStates ceiling_states = {sfBlendAlpha, sfTransform_Identity, ceiling_texture, NULL};
        
//         sfRenderWindow_drawPrimitives(window, vertices_floor, screen_width * 2, sfLines, &floor_states);
//         sfRenderWindow_drawPrimitives(window, vertices_ceiling, screen_width * 2, sfLines, &ceiling_states);
//     }
// }*/

// void draw_floor_and_ceiling(sfRenderWindow *window, game_t *game)
// {
//     sfVector2u win = game->game_variable.size_window;
//     sfVector2u floor_tex_size = sfTexture_getSize(game->all_text.level1_floor);
//     sfVector2u ceiling_tex_size = sfTexture_getSize(game->all_text.level1_ceiling);
//     float texture_scale = 0.2f; // Controls how large the texture appears
    
//     for (int y = win.y / 2; y < win.y; y++) {
//         // Calculate ray directions for left and right edges of the screen
//         sfVector2f raydirleft = {cos(game->player->angle - FOV/2), sin(game->player->angle - FOV/2)};
//         sfVector2f raydirright = {cos(game->player->angle + FOV/2), sin(game->player->angle + FOV/2)};
        
//         // Calculate distance to the floor for this row
//         float row_distance = (win.y / 2.0) / (y - win.y / 2.0);
        
//         // Calculate step size for the ray at this distance
//         sfVector2f floor_step = {
//             row_distance * (raydirright.x - raydirleft.x) / win.x,
//             row_distance * (raydirright.y - raydirleft.y) / win.x
//         };
        
//         // Calculate starting position for the floor ray
//         sfVector2f floor = {
//             game->player->x / TILE_SIZE + row_distance * raydirleft.x,
//             game->player->y / TILE_SIZE + row_distance * raydirleft.y
//         };
        
//         // Create vertex arrays for this row
//         sfVertex vertices_floor[win.x * 2];
//         sfVertex vertices_ceiling[win.x * 2];
        
//         for (int x = 0; x < win.x; x++) {
//             // Calculate absolute world position (not relative to player)
//             int cell_x = (int)floor.x;
//             int cell_y = (int)floor.y;
            
//             // Calculate texture coordinates based on position within the cell
//             // This creates a fixed grid effect
//             float tx = (floor.x - cell_x) * floor_tex_size.x;
//             float ty = (floor.y - cell_y) * floor_tex_size.y;
            
//             // For better tunnel effect, scale the texture coordinates
//             tx *= texture_scale;
//             ty *= texture_scale;
            
//             // Set floor vertices
//             vertices_floor[x * 2].position = (sfVector2f){x, y};
//             vertices_floor[x * 2].color = sfWhite;
//             vertices_floor[x * 2].texCoords = (sfVector2f){tx, ty};
            
//             vertices_floor[x * 2 + 1].position = (sfVector2f){x + 1, y};
//             vertices_floor[x * 2 + 1].color = sfWhite;
//             vertices_floor[x * 2 + 1].texCoords = (sfVector2f){tx + 1, ty};
            
//             // Calculate ceiling y position (mirror of floor)
//             int ceiling_y = win.y - y - 1;
            
//             // Set ceiling vertices - using same texture coordinates for tunnel effect
//             vertices_ceiling[x * 2].position = (sfVector2f){x, ceiling_y};
//             vertices_ceiling[x * 2].color = sfWhite;
//             vertices_ceiling[x * 2].texCoords = (sfVector2f){tx, ty};
            
//             vertices_ceiling[x * 2 + 1].position = (sfVector2f){x + 1, ceiling_y};
//             vertices_ceiling[x * 2 + 1].color = sfWhite;
//             vertices_ceiling[x * 2 + 1].texCoords = (sfVector2f){tx + 1, ty};
            
//             // Move to next position
//             floor.x += floor_step.x;
//             floor.y += floor_step.y;
//         }
        
//         // Draw the floor and ceiling for this row
//         sfRenderStates floor_states = {sfBlendAlpha, sfTransform_Identity, game->all_text.level1_floor, NULL};
//         sfRenderStates ceiling_states = {sfBlendAlpha, sfTransform_Identity, game->all_text.level1_ceiling, NULL};
        
//         sfRenderWindow_drawPrimitives(window, vertices_floor, win.x * 2, sfLines, &floor_states);
//         sfRenderWindow_drawPrimitives(window, vertices_ceiling, win.x * 2, sfLines, &ceiling_states);
//     }
// }

// // void draw_floor_and_ceiling(sfRenderWindow *window, game_t *game)
// // {
// //     player_t *player = game->player;
// //     sfVector2u win = game->game_variable.size_window;
// //     sfVector2f direction = {cos(player->angle), sin(player->angle)};
// //     sfVector2f plane = {-direction.y, direction.x * FOV};
// //     sfVector2f position = {player->x / TILE_SIZE, player->y / TILE_SIZE};
// //     float camera_z = win.y * 0.5f;
// //     sfVertexArray_clear(game->all_text.floorpixel);
// //     sfVertexArray_clear(game->all_text.ceilpixel);
// //     sfVertexArray *floorpixel = game->all_text.floorpixel;
// //     sfVertexArray *ceilpixel = game->all_text.ceilpixel;
// //     for (int y = win.y / 2; y < win.y; y++) {
// //         sfVector2f raydirleft = {direction.x - plane.x, direction.y - plane.y};
// //         sfVector2f raydirright = {direction.x + plane.x, direction.y + plane.y};
// //         float rowdistance = camera_z / ((float)y - win.y / 2);
// //         sfVector2f floorstep = {
// //             (rowdistance * (raydirright.x - raydirleft.x)) / win.x,
// //             (rowdistance * (raydirright.y - raydirleft.y)) / win.x};
// //         sfVector2f floor = {
// //             (position.x + (rowdistance * raydirleft.x)),
// //             (position.y + (rowdistance * raydirleft.y))};
// //         for (int x = 0; x < win.x; x++) {
// //             sfVector2i cell = {(int)floor.x, (int)floor.y};
// //             sfVector2u textsize = sfTexture_getSize(game->all_text.level1_floor);
// //             sfVector2f textcoord = {(textsize.x * (floor.x - (float)cell.x)),
// //                 (textsize.y * (floor.y - (float)cell.y))};
// //             sfVertexArray_append(floorpixel, (sfVertex){.position = {x, y}, .texCoords = textcoord, .color = sfWhite});
// //             floor.x += floorstep.x;
// //             floor.y += floorstep.y;
// //         }
// //         int ceiling_y = win.y - y - 1;
// //         rowdistance = camera_z / ((float)ceiling_y - win.y / 2);
// //         sfVector2f raydirleft_ceiling = {-direction.x + plane.x, -direction.y + plane.y};
// //         sfVector2f raydirright_ceiling = {-direction.x - plane.x, -direction.y - plane.y};
// //         floorstep.x = (rowdistance * (raydirright_ceiling.x - raydirleft_ceiling.x)) / win.x;
// //         floorstep.y = (rowdistance * (raydirright_ceiling.y - raydirleft_ceiling.y)) / win.x;
// //         sfVector2f ceiling = {
// //             (position.x + (rowdistance * raydirleft_ceiling.x)),
// //             (position.y + (rowdistance * raydirleft_ceiling.y))};
// //         for (int x = 0; x < win.x; x++) {
// //             sfVector2i cell = {(int)ceiling.x, (int)ceiling.y};
// //             sfVector2u textsize = sfTexture_getSize(game->all_text.level1_ceiling);
// //             sfVector2f textcoord;
// //             textcoord.x = (textsize.x * (ceiling.x - (float)cell.x));
// //             textcoord.y = (textsize.y * (ceiling.y - (float)cell.y));
// //             sfVertexArray_append(ceilpixel, (sfVertex){.position = {x, ceiling_y}, .texCoords = textcoord, .color = sfWhite});
// //             ceiling.x += floorstep.x;
// //             ceiling.y += floorstep.y;
// //         }
// //     }
// //     sfRenderStates stats1 = {.blendMode = sfBlendAlpha, .transform = sfTransform_Identity, .texture = game->all_text.level1_ceiling};
// //     sfRenderStates stats = {.blendMode = sfBlendAlpha, .transform = sfTransform_Identity, .texture = game->all_text.level1_floor};
// //     sfRenderWindow_drawVertexArray(window, floorpixel, &stats);
// //     sfRenderWindow_drawVertexArray(window, ceilpixel, &stats1);
// // }

// // void render_wall_column(sfRenderWindow *window, int column, float wall_height,
// //     sfColor color)
// // {
// //     sfVector2u size = sfRenderWindow_getSize(window);
// //     float start_y = (size.y - wall_height) / 2;
// //     sfRectangleShape *line = sfRectangleShape_create();
// //     float column_width = size.x / NUM_RAYS;

// //     sfRectangleShape_setPosition(line, (sfVector2f) {column, start_y});
// //     sfRectangleShape_setSize(line, (sfVector2f){column_width, wall_height});
// //     sfRectangleShape_setFillColor(line, color);
// //     sfRenderWindow_drawRectangleShape(window, line, NULL);
// //     sfRectangleShape_destroy(line);
// // }
// //i * (game->game_variable.size_window.x / NUM_RAYS)

// static void calculate_columns(block_t *block, game_t *game, float *first_col, float *second_col)
// {
//     *first_col = floor(block->old_i * (game->game_variable.size_window.x / NUM_RAYS));
//     *second_col = ceil(block->new_i * (game->game_variable.size_window.x / NUM_RAYS));
//     if (block->old_i > 0) {
//         *first_col -= 1;
//     }
// }

// static void calculate_vertices(sfVector2u size, block_t *block, float first_col, float second_col,
//     sfVector2f vertices[4])
// {
//     vertices[0] = (sfVector2f){first_col, (size.y + block->wall_height1) / 2};
//     vertices[1] = (sfVector2f){second_col, (size.y + block->wall_height2) / 2};
//     vertices[2] = (sfVector2f){second_col, ((size.y - block->wall_height2) / 2)};
//     vertices[3] = (sfVector2f){first_col, ((size.y - block->wall_height1) / 2)};
// }


// static sfVertexArray* create_quad(sfVector2f vertices[4], block_t *block, game_t *game, int material)
// {
//     sfVector2f pos1 = {game->player->x + cos(block->ray_angle1) * block->distance1,
//         game->player->y + sin(block->ray_angle1) * block->distance1};
//     sfVector2f pos2 = {game->player->x + cos(block->ray_angle2) * block->distance2,
//         game->player->y + sin(block->ray_angle2) * block->distance2};
//     float x1;
//     float x2;
//     if (block->side1 == 0) {
//         x1 = pos1.y - floor(pos1.y / TILE_SIZE) * TILE_SIZE;
//         x2 = pos2.y - floor(pos2.y / TILE_SIZE) * TILE_SIZE;
//     } else {
//         x1 = pos1.x - floor(pos1.x / TILE_SIZE) * TILE_SIZE;
//         x2 = pos2.x - floor(pos2.x / TILE_SIZE) * TILE_SIZE;
//     }
//     sfVector2u size = sfTexture_getSize(game->all_text.level1_wall_1);
//     float t1 = x1 * size.x / TILE_SIZE;
//     float t2 = x2 * size.x / TILE_SIZE;
//     if (block->side1 == 0 && cos(block->ray_angle1) < 0) {
//         t1 = size.x - t1;
//         t2 = size.x - t2;
//     }
//     if (block->side1 == 1 && sin(block->ray_angle1) < 0) {
//         t1 = size.x - t1;
//         t2 = size.x - t2;
//     }
//     sfVertexArray *trapez = sfVertexArray_create();
//     sfVertex v1 = {.position = vertices[0], .color = sfWhite, .texCoords = {t1, 0}};
//     sfVertex v2 = {.position = vertices[1], .color = sfWhite, .texCoords = {t2, 0}};
//     sfVertex v3 = {.position = vertices[2], .color = sfWhite, .texCoords = {t2, size.y}};
//     sfVertex v4 = {.position = vertices[3], .color = sfWhite, .texCoords = {t1, size.y}};

//     sfVertexArray_append(trapez, v1);
//     sfVertexArray_append(trapez, v2);
//     sfVertexArray_append(trapez, v3);
//     sfVertexArray_append(trapez, v4);
//     sfVertexArray_setPrimitiveType(trapez, sfQuads);
//     return trapez;
// }

// void render_wall_convex(sfRenderWindow *window, block_t *block, int material, game_t *game)
// {
//     sfVector2u size;
//     float first_col;
//     float second_col;
//     sfVector2f vertices[4];
//     sfVertexArray *trapez;
//     sfRenderStates states = {.blendMode = sfBlendAlpha,
//         .transform = sfTransform_Identity, .texture = game->all_text.level1_wall_1};

//     size = sfRenderWindow_getSize(window);
//     calculate_columns(block, game, &first_col, &second_col);
//     calculate_vertices(size, block, first_col, second_col, vertices);
//     trapez = create_quad(vertices, block, game, material);
//     sfRenderWindow_drawVertexArray(window, trapez, &states);
//     sfVertexArray_destroy(trapez);
// }

// void update_player(game_t *game, player_t *player)
// {
//     int move_speed = 2;
//     float rotation_speed = 0.03;
//     float tmp_x;
//     float tmp_y;

//     if (game->is_in_pause == true)
//         return;
//     if (sfKeyboard_isKeyPressed(sfKeyZ) ||
//     sfKeyboard_isKeyPressed(sfKeyUp)) {
//         tmp_x = player->x + move_speed * cos(player->angle);
//         tmp_y = player->y + move_speed * sin(player->angle);
//         if (!is_wall(game->room_manager, tmp_x, tmp_y) || GOD_MODE) {
//             player->x = tmp_x;
//             player->y = tmp_y;
//         }
//     }
//     if (sfKeyboard_isKeyPressed(sfKeyS) ||
//     sfKeyboard_isKeyPressed(sfKeyDown)) {
//         tmp_x = player->x - move_speed * cos(player->angle);
//         tmp_y = player->y - move_speed * sin(player->angle);
//         if (!is_wall(game->room_manager, tmp_x, tmp_y) || GOD_MODE) {
//             player->x = tmp_x;
//             player->y = tmp_y;
//         }
//     }
//     if (sfKeyboard_isKeyPressed(sfKeyQ) ||
//     sfKeyboard_isKeyPressed(sfKeyLeft))
//         player->angle -= rotation_speed;
//     else if (sfKeyboard_isKeyPressed(sfKeyD) ||
//     sfKeyboard_isKeyPressed(sfKeyRight))
//         player->angle += rotation_speed;
// }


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

/*
#include "game.h"

void render_floor_ceiling(sfRenderWindow *window, player_t *player, sfTexture *floor_texture, sfTexture *ceiling_texture)
{
    int screen_width = 1920;
    int screen_height = 1080;
    float fov = M_PI / 3; // 60 degrees

    // Pre-calculate texture dimensions
    sfVector2u floor_tex_size = sfTexture_getSize(floor_texture);
    sfVector2u ceiling_tex_size = sfTexture_getSize(ceiling_texture);

    // For each horizontal line on the screen from the middle down for floor
    for (int y = screen_height / 2; y < screen_height; y++) {
        // Ray direction for leftmost ray (x = 0) and rightmost ray (x = screen_width)
        float ray_dir_x0 = cos(player->direction - fov/2);
        float ray_dir_y0 = sin(player->direction - fov/2);
        float ray_dir_x1 = cos(player->direction + fov/2);
        float ray_dir_y1 = sin(player->direction + fov/2);

        // Calculate the real world distance from the player to the floor for the current row
        float row_distance = (screen_height / 2.0) / (y - screen_height / 2.0);
        
        // Calculate the real world step vector for this row
        float floor_step_x = row_distance * (ray_dir_x1 - ray_dir_x0) / screen_width;
        float floor_step_y = row_distance * (ray_dir_y1 - ray_dir_y0) / screen_width;

        // Starting position
        float floor_x = player->position.x / 32.0 + row_distance * ray_dir_x0;
        float floor_y = player->position.y / 32.0 + row_distance * ray_dir_y0;

        sfVertex vertices_floor[screen_width * 2];
        sfVertex vertices_ceiling[screen_width * 2];

        for (int x = 0; x < screen_width; x++) {
            // Get the texture coordinates
            int tx = (int)(floor_x * floor_tex_size.x) % floor_tex_size.x;
            int ty = (int)(floor_y * floor_tex_size.y) % floor_tex_size.y;

            // Floor
            vertices_floor[x * 2].position = (sfVector2f){x, y};
            vertices_floor[x * 2].color = sfWhite;
            vertices_floor[x * 2].texCoords = (sfVector2f){tx, ty};
            
            vertices_floor[x * 2 + 1].position = (sfVector2f){x + 1, y};
            vertices_floor[x * 2 + 1].color = sfWhite;
            vertices_floor[x * 2 + 1].texCoords = (sfVector2f){tx + 1, ty};

            // Ceiling (screen_height - y - 1 is the equivalent pixel on the ceiling)
            int ceiling_y = screen_height - y - 1;
            vertices_ceiling[x * 2].position = (sfVector2f){x, ceiling_y};
            vertices_ceiling[x * 2].color = sfWhite;
            vertices_ceiling[x * 2].texCoords = (sfVector2f){tx, ty};
            
            vertices_ceiling[x * 2 + 1].position = (sfVector2f){x + 1, ceiling_y};
            vertices_ceiling[x * 2 + 1].color = sfWhite;
            vertices_ceiling[x * 2 + 1].texCoords = (sfVector2f){tx + 1, ty};

            // Advance to next position
            floor_x += floor_step_x;
            floor_y += floor_step_y;
        }

        sfRenderStates floor_states = {sfBlendAlpha, sfTransform_Identity, floor_texture, NULL};
        sfRenderStates ceiling_states = {sfBlendAlpha, sfTransform_Identity, ceiling_texture, NULL};
        
        sfRenderWindow_drawPrimitives(window, vertices_floor, screen_width * 2, sfLines, &floor_states);
        sfRenderWindow_drawPrimitives(window, vertices_ceiling, screen_width * 2, sfLines, &ceiling_states);
    }
}*/

void draw_floor_and_ceiling(sfRenderWindow *window, game_t *game)
{
    sfVector2u win = game->game_variable.size_window;
    sfVector2u floor_tex_size = sfTexture_getSize(game->all_text.level1_floor);
    sfVector2u ceiling_tex_size = sfTexture_getSize(game->all_text.level1_ceiling);
    float texture_scale = 0.2f; // Controls how large the texture appears
    
    for (int y = win.y / 2; y < win.y; y++) {
        // Calculate ray directions for left and right edges of the screen
        sfVector2f raydirleft = {cos(game->player->angle - FOV/2), sin(game->player->angle - FOV/2)};
        sfVector2f raydirright = {cos(game->player->angle + FOV/2), sin(game->player->angle + FOV/2)};
        
        // Calculate distance to the floor for this row
        float row_distance = (win.y / 2.0) / (y - win.y / 2.0);
        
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
        
        for (int x = 0; x < win.x; x++) {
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
        
        // Draw the floor and ceiling for this row
        sfRenderStates floor_states = {sfBlendAlpha, sfTransform_Identity, game->all_text.level1_floor, NULL};
        sfRenderStates ceiling_states = {sfBlendAlpha, sfTransform_Identity, game->all_text.level1_ceiling, NULL};
        
        sfRenderWindow_drawPrimitives(window, vertices_floor, win.x * 2, sfLines, &floor_states);
        sfRenderWindow_drawPrimitives(window, vertices_ceiling, win.x * 2, sfLines, &ceiling_states);
    }
}

// void draw_floor_and_ceiling(sfRenderWindow *window, game_t *game)
// {
//     player_t *player = game->player;
//     sfVector2u win = game->game_variable.size_window;
//     sfVector2f direction = {cos(player->angle), sin(player->angle)};
//     sfVector2f plane = {-direction.y, direction.x * FOV};
//     sfVector2f position = {player->x / TILE_SIZE, player->y / TILE_SIZE};
//     float camera_z = win.y * 0.5f;
//     sfVertexArray_clear(game->all_text.floorpixel);
//     sfVertexArray_clear(game->all_text.ceilpixel);
//     sfVertexArray *floorpixel = game->all_text.floorpixel;
//     sfVertexArray *ceilpixel = game->all_text.ceilpixel;
//     for (int y = win.y / 2; y < win.y; y++) {
//         sfVector2f raydirleft = {direction.x - plane.x, direction.y - plane.y};
//         sfVector2f raydirright = {direction.x + plane.x, direction.y + plane.y};
//         float rowdistance = camera_z / ((float)y - win.y / 2);
//         sfVector2f floorstep = {
//             (rowdistance * (raydirright.x - raydirleft.x)) / win.x,
//             (rowdistance * (raydirright.y - raydirleft.y)) / win.x};
//         sfVector2f floor = {
//             (position.x + (rowdistance * raydirleft.x)),
//             (position.y + (rowdistance * raydirleft.y))};
//         for (int x = 0; x < win.x; x++) {
//             sfVector2i cell = {(int)floor.x, (int)floor.y};
//             sfVector2u textsize = sfTexture_getSize(game->all_text.level1_floor);
//             sfVector2f textcoord = {(textsize.x * (floor.x - (float)cell.x)),
//                 (textsize.y * (floor.y - (float)cell.y))};
//             sfVertexArray_append(floorpixel, (sfVertex){.position = {x, y}, .texCoords = textcoord, .color = sfWhite});
//             floor.x += floorstep.x;
//             floor.y += floorstep.y;
//         }
//         int ceiling_y = win.y - y - 1;
//         rowdistance = camera_z / ((float)ceiling_y - win.y / 2);
//         sfVector2f raydirleft_ceiling = {-direction.x + plane.x, -direction.y + plane.y};
//         sfVector2f raydirright_ceiling = {-direction.x - plane.x, -direction.y - plane.y};
//         floorstep.x = (rowdistance * (raydirright_ceiling.x - raydirleft_ceiling.x)) / win.x;
//         floorstep.y = (rowdistance * (raydirright_ceiling.y - raydirleft_ceiling.y)) / win.x;
//         sfVector2f ceiling = {
//             (position.x + (rowdistance * raydirleft_ceiling.x)),
//             (position.y + (rowdistance * raydirleft_ceiling.y))};
//         for (int x = 0; x < win.x; x++) {
//             sfVector2i cell = {(int)ceiling.x, (int)ceiling.y};
//             sfVector2u textsize = sfTexture_getSize(game->all_text.level1_ceiling);
//             sfVector2f textcoord;
//             textcoord.x = (textsize.x * (ceiling.x - (float)cell.x));
//             textcoord.y = (textsize.y * (ceiling.y - (float)cell.y));
//             sfVertexArray_append(ceilpixel, (sfVertex){.position = {x, ceiling_y}, .texCoords = textcoord, .color = sfWhite});
//             ceiling.x += floorstep.x;
//             ceiling.y += floorstep.y;
//         }
//     }
//     sfRenderStates stats1 = {.blendMode = sfBlendAlpha, .transform = sfTransform_Identity, .texture = game->all_text.level1_ceiling};
//     sfRenderStates stats = {.blendMode = sfBlendAlpha, .transform = sfTransform_Identity, .texture = game->all_text.level1_floor};
//     sfRenderWindow_drawVertexArray(window, floorpixel, &stats);
//     sfRenderWindow_drawVertexArray(window, ceilpixel, &stats1);
// }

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
    *first_col = floor(block->old_i *
        (game->game_variable.size_window.x / NUM_RAYS));
    *second_col = ceil(block->new_i *
        (game->game_variable.size_window.x / NUM_RAYS));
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
            return game->all_text.level1_wall_1;
        case 2:
            return game->all_text.level1_floor;
        default:
            return game->all_text.level1_wall_1;
    }
}

static init_vertex(sfVertex *v1, sfVertex *v2,
    block_t *block, sfVector2u texture_size)
{
    (*v1).texCoords = (sfVector2f){block->tex_u1 * texture_size.x, 0};
    (*v2).texCoords = (sfVector2f){block->tex_u2 * texture_size.x, 0};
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
    v3.texCoords = (sfVector2f){block->tex_u2 * texture_size.x,
        texture_size.y};
    v4.texCoords = (sfVector2f){block->tex_u1 * texture_size.x,
        texture_size.y};
    sfVertexArray_append(quad, v1);
    sfVertexArray_append(quad, v2);
    sfVertexArray_append(quad, v3);
    sfVertexArray_append(quad, v4);
    return quad;
}

void render_wall_convex(sfRenderWindow *window, block_t *block, int material, game_t *game)
{
    sfVector2u size;
    float first_col;
    float second_col;
    sfVector2f vertices[4];
    sfVertexArray *trapez;
    sfRenderStates states = {.blendMode = sfBlendAlpha,
        .transform = sfTransform_Identity,
        .texture = game->all_text.level1_wall_1};

    size = sfRenderWindow_getSize(window);
    calculate_columns(block, game, &first_col, &second_col);
    calculate_vertices(size, block, first_col, second_col, vertices);
    trapez = create_quad(vertices, block, game, material);
    sfRenderWindow_drawVertexArray(window, trapez, &states);
    sfVertexArray_destroy(trapez);
}

void try_move_player(game_t *game, player_t *player, float new_x, float new_y)
{
    if (!is_wall(game->room_manager, new_x, player->y))
        player->x = new_x;
    if (!is_wall(game->room_manager, player->x, new_y))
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
        try_move_player(game, player, tmp_x, tmp_y);
    }
    if (sfKeyboard_isKeyPressed(sfKeyS) ||
    sfKeyboard_isKeyPressed(sfKeyDown)) {
        tmp_x = player->x - move_speed * cos(player->angle);
        tmp_y = player->y - move_speed * sin(player->angle);
        try_move_player(game, player, tmp_x, tmp_y);
    }
    if (sfKeyboard_isKeyPressed(sfKeyQ) ||
    sfKeyboard_isKeyPressed(sfKeyLeft))
        player->angle -= rotation_speed;
    else if (sfKeyboard_isKeyPressed(sfKeyD) ||
    sfKeyboard_isKeyPressed(sfKeyRight))
        player->angle += rotation_speed;
}
