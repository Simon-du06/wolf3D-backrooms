/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

int update_sens(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->settings.mouse_sensitivity = atoi(value);
    return 0;
}

int update_music(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->settings.music_volume = atoi(value);
    return 0;
}

int update_sfx(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->settings.sfx_volume = atoi(value);
    return 0;
}

int update_h(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->game_variable.health = atoi(value);
    return 0;
}

int update_stam(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->game_variable.stamina = atoi(value);
    return 0;
}
