/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

int basic_init(game_t *game)
{
    game->settings.mouse_sensitivity = 1;
    game->settings.music_volume = 100;
    game->settings.sfx_volume = 100;
    game->game_variable.health = 100;
    game->game_variable.stamina = 100;
    game->game_variable.sanity = 100;
    game->player->x = 100;
    game->player->y = 100;
    game->player->angle = 0.0f;
    game->narrative.chapter = 0;
    game->game_variable.score = 0;
    return 0;
}

void base_init(game_t *game)
{
    game->settings.mouse_sensitivity = -1;
    game->settings.music_volume = -1;
    game->settings.sfx_volume = -1;
    game->game_variable.health = -1;
    game->game_variable.stamina = -1;
    game->game_variable.sanity = -1;
    game->player->x = -1;
    game->player->y = -1;
    game->player->angle = -1.0f;
    game->narrative.chapter = -1;
    game->game_variable.score = -1;
    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        game->ui.inventory_ui.ui_items[i].id = -1;
    }
}

static void init_game_from_load(game_t *game, char *line)
{
    char *token = NULL;
    char *tkn_ptr;

    token = __strtok_r(line, ";", &tkn_ptr);
    associate_value(token, game, &tkn_ptr);
}

static int get_wrong_player(game_t *game)
{
    if (game->player->x == -1)
        return 1;
    if (game->player->y == -1)
        return 1;
    if (game->player->angle == -1)
        return 1;
    if (game->narrative.chapter == -1)
        return 1;
    if (game->game_variable.score == -1)
        return 1;
    return 0;
}

static int wrong_file(game_t *game)
{
    if (game->settings.mouse_sensitivity == -1)
        return 1;
    if (game->settings.music_volume == -1)
        return 1;
    if (game->settings.sfx_volume == -1)
        return 1;
    if (game->game_variable.health == -1)
        return 1;
    if (game->game_variable.stamina == -1)
        return 1;
    if (game->game_variable.sanity == -1)
        return 1;
    if (get_wrong_player(game))
        return 1;
    return 0;
}

int load(game_t *game)
{
    FILE *fd = fopen("./assets/save/backroom.save", "r");
    char *line = NULL;
    size_t size = 0;

    base_init(game);
    if (!fd)
        return basic_init(game);
    while (getline(&line, &size, fd) != -1) {
        init_game_from_load(game, line);
    }
    free(line);
    fclose(fd);
    if (wrong_file(game))
        return basic_init(game);
    return 0;
}
