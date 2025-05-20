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

static int update_inv(game_t *game, char *token, char **ptr)
{
    char *value = NULL;
    int id;
    int i = 0;

    for (char *value = __strtok_r(NULL, ";", ptr); value != NULL &&
    i < MAX_INVENTORY_ITEMS; value = __strtok_r(NULL, ";", ptr)) {
        id = atoi(value);
        game->ui.inventory_ui.ui_items[i].id = id;
        if (id == 1) {
            game->ui.inventory_ui.ui_items[i].texture = sfTexture_createFromFile(
                "./assets/textures/book.png", NULL);
            game->ui.inventory_ui.ui_items[i].icon = sfSprite_create();
            sfSprite_setTexture(game->ui.inventory_ui.ui_items[i].icon,
                game->ui.inventory_ui.ui_items[i].texture, sfTrue);
        } else if (id == 2) { // Knife
            game->ui.inventory_ui.ui_items[i].texture = sfTexture_createFromFile(
                "./assets/textures/knifeitem.png", NULL);
            game->ui.inventory_ui.ui_items[i].icon = sfSprite_create();
            sfSprite_setTexture(game->ui.inventory_ui.ui_items[i].icon,
                game->ui.inventory_ui.ui_items[i].texture, sfTrue);
        }
        i++;
    }
    
    return 0;
}

typedef int (*update_func_t)(game_t *, char *, char **);

typedef struct {
    const char *token;
    update_func_t func;
} token_func_pair_t;

int associate_value(char *token, game_t *game, char **ptr)
{
    token_func_pair_t token_funcs[] = {
        {"sensitivity", update_sens},
        {"music", update_music},
        {"sfx", update_sfx},
        {"health", update_h},
        {"stamina", update_stam},
        {"sanity", update_san},
        {"px", update_px},
        {"py", update_py},
        {"angle", update_angle},
        {"chapter", update_chapter},
        {"inventory", update_inv},
        {NULL, NULL}  // End marker
    };

    for (int i = 0; token_funcs[i].token != NULL; i++) {
        if (!strcmp(token, token_funcs[i].token)) {
            return token_funcs[i].func(game, token, ptr);
        }
    }
    
    return 84;
}
