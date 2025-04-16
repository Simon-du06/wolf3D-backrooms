/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

void render_map(sfRenderWindow *window, game_t *game)
{
    draw_floor_and_ceiling(window);
    cast_all_rays(window, game->player);
}

void render_level(game_t *game, sfRenderWindow *window)
{
    render_map(window, game);
    // Add other level rendering functions here
}

void render_main_menu(game_t *game)
{
    // Add main menu rendering functions here
}

void wich_render(game_t *game)
{
    if (game->level > 0) {
        render_level(game);
    } else {
        render_main_menu(game);
    }
}

void render(sfRenderWindow *window, game_t *game)
{
    sfRenderWindow_clear(window, sfBlack);
    wich_render(game);
    sfRenderWindow_display(window);
}