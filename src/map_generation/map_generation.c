/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"
#include <math.h>

static float dot(float x, float y, float a, float b)
{
    return x * a + y * b;
}

static float noise(float x, float y)
{
    return fmod(sin(dot(x, y, 12.8943, 4.3423)) * 43242.32432, 1.0);
}

static float sign_norm(float x)
{
    return (x < 0.0) ? -1.0 : 1.0;
}

static float fract(float x)
{
    return x - floor(x);
}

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

static void rotate(float x, float y, float angle, float *result_x, float *result_y)
{
    float c = cos(angle);
    float s = sin(angle);

    *result_x = x * c - y * s;
    *result_y = x * s + y * c;
}

int get_map_coo(int map_y, int map_x)
{
    float u = (float)map_x + 1.0 / 1.0;
    float v = (float)map_y / 5.0;
    float map_u = u;
    float map_v = v;
    float cell;

    map_u *= 0.5;
    map_v *= 0.5;
    rotate(map_u, map_v, M_PI / 4.0, &map_u, &map_v);
    cell = maze(map_u, map_v) * 4.0;
    return ((int)cell) % 2;
}
