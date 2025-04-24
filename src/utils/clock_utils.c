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

    if (!(*clock))
        return 0;
    time = sfClock_getElapsedTime((*clock));
    seconds = time.microseconds / 1000000.0;
    if (seconds > delay) {
        sfClock_restart((*clock));
        return 1;
    } else {
        return 0;
    }
}

void stop_or_resume_clock(game_t *game, int stop_or_resume)
{
    if (stop_or_resume == 0) {
        sfClock_destroy(game->game_variable.event_clock);
    } else {
        game->game_variable.event_clock = sfClock_create();
    }
}

void init_texture(sfSprite **sprite, sfTexture **texture,
    const char *path, sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    sfVector2u tex_size;
    sfVector2f scale;

    *sprite = sfSprite_create();
    *texture = sfTexture_createFromFile(path, NULL);
    tex_size = sfTexture_getSize(*texture);
    scale.x = (float)win_size.x / tex_size.x;
    scale.y = (float)win_size.y / tex_size.y;
    sfSprite_setTexture(*sprite, *texture, sfTrue);
    sfSprite_setScale(*sprite, scale);
}
