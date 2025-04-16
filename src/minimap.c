/*
** EPITECH PROJECT, 2025
** minimap
** File description:
** display minimap
*/

#include "game.h"

void display_minimap(sfRenderWindow *window, player_t *player)
{
    sfVertex vertexi;
    sfVertexArray *mini_map = sfVertexArray_create();
    sfVector2f minim_pos = {0, 0};
    sfVector2f rotation;
    sfVector2f offset;
    sfVector2f world;
    int minim_size = 100;
    int view_range = 50;
    float scale = minim_size / view_range;

    sfVertexArray_setPrimitiveType(mini_map, sfPoints);
    for (int i = 0; i < minim_size; i++) {
        for (int j = 0; j < minim_size; j++) {
            offset.x = (i - (minim_size / 2.0)) * ((2.0 * view_range) / minim_size);
            offset.y = (j - (minim_size / 2.0)) * ((2.0 * view_range) / minim_size);
            rotation.x = -offset.x * sin(-player->angle) - offset.y * cos(-player->angle);
            rotation.y = offset.x * cos(-player->angle) - offset.y * sin(-player->angle);
            world.x = player->x + rotation.x;
            world.y = player->y + rotation.y;
            vertexi.position = (sfVector2f){minim_pos.x + i, minim_pos.y + j};
            if (is_wall(world.x, world.y))
                vertexi.color = sfWhite;
            else
                vertexi.color = sfColor_fromRGBA(50, 50, 50, 150);
            sfVertexArray_append(mini_map, vertexi);
        }
    }
    sfRenderWindow_drawVertexArray(window, mini_map, NULL);
    sfVertexArray_destroy(mini_map);
}