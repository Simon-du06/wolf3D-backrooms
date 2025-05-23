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
        sfMusic_createFromFile("./assets/sound_effect/click.mp3");
    game->sound_effects.main_music =
        sfMusic_createFromFile(
        "./assets/music/it's_just_a_burning_memory.mp3");
    game->sound_effects.elevator =
        sfMusic_createFromFile("./assets/sound_effect/elevator.mp3");
    game->sound_effects.hotel_room =
        sfMusic_createFromFile("./assets/music/hotel.mp3");
    game->sound_effects.pool_room =
    sfMusic_createFromFile("./assets/music/poolroom.mp3");
    game->sound_effects.gunshot =
    sfMusic_createFromFile("./assets/sound_effect/shot.mp3");
    game->sound_effects.buzzing =
    sfMusic_createFromFile("./assets/sound_effect/buzzing.mp3");
}
