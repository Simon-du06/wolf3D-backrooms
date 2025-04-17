/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"
#include <math.h>

float dot(float x, float y, float a, float b)
{
    return x * a + y * b;
}

float noise(float x, float y)
{
    return fmod(sin(dot(x, y, 12.8943, 4.3423)) * 43242.32432, 1.0);
}

float sign_norm(float x)
{
    return (x < 0.0) ? -1.0 : 1.0;
}

float fract(float x)
{
    return x - floor(x);
}

void rotate(sfVector2f vec, float angle, float *result_x, float *result_y)
{
    float c = cos(angle);
    float s = sin(angle);

    *result_x = vec.x * c - vec.y * s;
    *result_y = vec.x * s + vec.y * c;
}
