/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

void init_sound(game_t *game)
{
    game->sound_effects.click =
        sfMusic_createFromFile("./assets/music/click.mp3");
}
