/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"
#include <math.h>

static float maze(float u, float v)
{
    float a_x = floor(u);
    float a_y = floor(v);
    float b_x = fract(u);
    float b_y = fract(v);
    float d = sign_norm(noise(a_x, a_y) - 0.5);
    float stripe = (1.0 - fabs(fract(b_y + d * b_x) - 0.5)) / 1.;

    return stripe;
}

int get_map_material(room_manager_t *manager, int map_y, int map_x)
{
    float u = (float)map_x - 2.0 / 2.0;
    float v = (float)map_y - 2.0 / 2.0;
    float map_u = u;
    float map_v = v;
    float cell;
    int room_material = add_room(manager, u, v);

    if (room_material != 0) {
        if (room_material == -1)
            return 0;
        return room_material;
    }
    map_u *= 0.25;
    map_v *= 0.25;
    rotate((sfVector2f) {map_u, map_v}, M_PI / 4.0, &map_u, &map_v);
    cell = maze(map_u, map_v) * 4.0;
    return ((int)cell) % 2;
}
