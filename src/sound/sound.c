/*
** EPITECH PROJECT, 2025
** init_controls
** File description:
** Control initialization functions for Wolf3D (Backrooms)
*/

#include "game.h"

static int is_pause(game_t *game, sfMusic *music)
{
    return (game->is_in_pause == false &&
        sfMusic_getStatus(music) == sfPaused);
}

void update_sound(game_t *game)
{
    sfMusic_setVolume(game->sound_effects.main_music,
    game->settings.music_volume);
    sfMusic_setVolume(game->sound_effects.hotel_room,
    game->settings.music_volume);
    sfMusic_setVolume(game->sound_effects.click, game->settings.sfx_volume);
    sfMusic_setVolume(game->sound_effects.elevator, game->settings.sfx_volume);
    sfMusic_setVolume(game->sound_effects.gunshot, game->settings.sfx_volume);
    sfMusic_setVolume(game->sound_effects.buzzing, game->settings.sfx_volume);
    if (game->is_in_pause == true) {
        sfMusic_pause(game->sound_effects.main_music);
        sfMusic_pause(game->sound_effects.hotel_room);
        sfMusic_pause(game->sound_effects.pool_room);
    }
    if (is_pause(game, game->sound_effects.main_music))
        sfMusic_play(game->sound_effects.main_music);
    if (is_pause(game, game->sound_effects.hotel_room))
        sfMusic_play(game->sound_effects.hotel_room);
    if (is_pause(game, game->sound_effects.pool_room))
        sfMusic_play(game->sound_effects.pool_room);
}
