/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

sfVertexArray *create_flashlight(sfVector2f pos, sfVector2f size, sfColor color)
{
    sfVertexArray *flashlight = sfVertexArray_create();
    sfVertex v1 = {.position = {pos.x, pos.y}, .color = color};
    sfVertex v2 = {.position = {pos.x + size.x, pos.y}, .color = color};
    sfVertex v3 = {.position = {pos.x + size.x, pos.y + size.y}, .color = color};
    sfVertex v4 = {.position = {pos.x, pos.y + size.y}, .color = color};

    sfVertexArray_setPrimitiveType(flashlight, sfQuads);
    sfVertexArray_append(flashlight, v1);
    sfVertexArray_append(flashlight, v2);
    sfVertexArray_append(flashlight, v3);
    sfVertexArray_append(flashlight, v4);

    return flashlight;
}

void draw_flashlight(game_t *game)
{
    sfVector2f pos = {game->player->x, game->player->y};
    sfVector2f size = {game->game_variable.size_window.x,
        game->game_variable.size_window.y};
    sfColor color = {255, 255, 255, 255};
    sfVertexArray *flashlight = create_flashlight(pos, size, color);

    sfRenderWindow_drawVertexArray(game->game_variable.window,
        flashlight, NULL);
    sfVertexArray_destroy(flashlight);
}
