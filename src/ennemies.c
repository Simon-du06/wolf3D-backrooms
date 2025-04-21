/*
** EPITECH PROJECT, 2025
** ennemies
** File description:
** contain what is needed to animate ennemies and display them
*/

#include "game.h"

static void move_rect(sfIntRect *rect, int offset, int max_value)
{
    rect->left += offset;
    if (max_value <= rect->left)
        rect->left = 0;
}

void update_game(sfClock *clock, sfIntRect *rect, sfRenderWindow *window)
{
    sfTime time;
    float seconds;

    time = sfClock_getElapsedTime(clock);
    seconds = time.microseconds / 100000.0;
    if (seconds > 1.0) {
        move_rect(rect, 32, 192);
        sfClock_restart(clock);
    }
}

enemy_t *init_ennemy(char *path, sfIntRect rect, sfVector2f scale)
{
    enemy_t *result = malloc(sizeof(enemy_t));

    if (result == NULL)
        return NULL;
    result->texture = sfTexture_createFromFile(path, NULL);
    result->rect = rect;
    result->scale = scale;
    result->sprite = sfSprite_create();
    sfSprite_setScale(result->sprite, scale);
    sfSprite_setTexture(result->sprite, result->texture, sfTrue);
    return result;
}
