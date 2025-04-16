/*
** EPITECH PROJECT, 2025
** minimap
** File description:
** display minimap
*/

#include "game.h"

void display_minimap(sfRenderWindow *window, int x, int y)
{
    sfVertex vertexi;
    sfVertexArray *mini_map = sfVertexArray_create();

    for (int i = x - 100; i < x + 100; i++) {
        for (int j = y - 100; j < y + 100; j++) {
            if (is_wall(i, j)) {
                vertexi.position = (sfVector2f){i, j};
                vertexi.color = sfWhite;
                vertexi.texCoords = (sfVector2f){0, 0};
                sfVertexArray_append(mini_map, vertexi);
            }
        }
    }
    sfVertexArray_setPrimitiveType(mini_map, sfPoints);
    sfRenderWindow_drawVertexArray(window, mini_map, NULL);
    sfVertexArray_destroy(mini_map);
}