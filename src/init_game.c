/*
** EPITECH PROJECT, 2025
** init_game.c
** File description:
** game initialization functions
*/

#include "game.h"

static sfRenderWindow *init_window(unsigned int width,
    unsigned int height, const char *title)
{
    sfRenderWindow *window;
    sfVideoMode video_mode = (sfVideoMode) {width, height, 32};

    window = sfRenderWindow_create(video_mode, title, sfDefaultStyle, NULL);
    sfRenderWindow_setFramerateLimit(window, 60);
    return window;
}

void destroy_game(game_t *game)
{
    if (!game)
        return;
    destroy_room_manager(game->room_manager);
    free(game->player);
    sfRenderWindow_destroy(game->window);
}

int init_game(game_t *game)
{
    game->window = init_window(WINDOW_X, WINDOW_Y, "wolf3d");
    if (!game->window)
        return 0;
    game->player = malloc(sizeof(player_t));
    if (!game->player) {
        sfRenderWindow_destroy(game->window);
        return 0;
    }
    init_player(game->player);
    game->room_manager = create_room_manager();
    if (!game->room_manager || !load_all_rooms(game->room_manager)) {
        free(game->player);
        sfRenderWindow_destroy(game->window);
        return 0;
    }
    game->map = NULL;
    game->level = MAIN_MENU;
    game->map->enemies = init_ennemy("assets/sprites/ducky.png", (sfIntRect) {0, 32, 32, 32}, (sfVector2f) {7, 7});
    return 1;
}
