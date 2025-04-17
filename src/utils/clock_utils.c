/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

int is_clock_good(sfClock **clock, float delay)
{
    sfTime time;
    float seconds;

    time = sfClock_getElapsedTime((*clock));
    seconds = time.microseconds / 1000000.0;
    if (seconds > delay) {
        sfClock_restart((*clock));
        return 1;
    } else {
        return 0;
    }
}
