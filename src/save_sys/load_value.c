/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

static int update_sens(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->settings.mouse_sensitivity = atoi(value);
    return 0;
}

static int update_music(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->settings.music_volume = atoi(value);
    return 0;
}

static int update_sfx(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->settings.sfx_volume = atoi(value);
    return 0;
}

static int update_h(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->game_variable.health = atoi(value);
    return 0;
}

static int update_stam(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->game_variable.stamina = atoi(value);
    return 0;
}

static int update_san(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->game_variable.sanity = atoi(value);
    return 0;
}

static int update_px(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->player->x = atoi(value);
    return 0;
}

static int update_py(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->player->y = atoi(value);
    return 0;
}

static int update_angle(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->player->angle = atof(value);
    return 0;
}

static int update_chapter(game_t *game, char *token, char **ptr)
{
    char *value = __strtok_r(NULL, ";", ptr);

    if (!value)
        return 84;
    game->narrative.chapter = atoi(value);
    if (game->narrative.chapter > 5
        || game->narrative.chapter < 0) {
        game->narrative.chapter = -1;
        return 0;
    }
    return 0;
}

int associate_value(char *token, game_t *game, char **ptr)
{
    if (!strcmp(token, "sensitivity"))
        return update_sens(game, token, ptr);
    if (!strcmp(token, "music"))
        return update_music(game, token, ptr);
    if (!strcmp(token, "sfx"))
        return update_sfx(game, token, ptr);
    if (!strcmp(token, "health"))
        return update_h(game, token, ptr);
    if (!strcmp(token, "stamina"))
        return update_stam(game, token, ptr);
    if (!strcmp(token, "sanity"))
        return update_san(game, token, ptr);
    if (!strcmp(token, "px"))
        return update_px(game, token, ptr);
    if (!strcmp(token, "py"))
        return update_py(game, token, ptr);
    if (!strcmp(token, "angle"))
        return update_angle(game, token, ptr);
    if (!strcmp(token, "chapter"))
        return update_chapter(game, token, ptr);
    return 84;
}
