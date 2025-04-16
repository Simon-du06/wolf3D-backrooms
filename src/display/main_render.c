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

void render_level(game_t *game)
{
    render_map(game->game_variable.window, game);
}

void render_main_menu(game_t *game)
{
    sfRenderWindow *window = game->game_variable.window;
    main_menu_t *menu = &game->ui.main_menu;

    if (menu->title)
        sfRenderWindow_drawText(window, menu->title, NULL);

    // Affiche les boutons (Play, Settings, Quit)
    sfRenderWindow_drawRectangleShape(window, menu->play.rect, NULL);
    sfRenderWindow_drawText(window, menu->play.text, NULL);

    sfRenderWindow_drawRectangleShape(window, menu->settings.rect, NULL);
    sfRenderWindow_drawText(window, menu->settings.text, NULL);

    sfRenderWindow_drawRectangleShape(window, menu->quit.rect, NULL);
    sfRenderWindow_drawText(window, menu->quit.text, NULL);
}

void render_settings_menu(game_t *game)
{
    sfRenderWindow *window = game->game_variable.window;
    settings_ui_t *set_ui = &game->ui.settings_ui;

    // Affiche le panel de fond
    if (set_ui->panel)
        sfRenderWindow_drawRectangleShape(window, set_ui->panel, NULL);

    // Affiche le titre
    if (set_ui->title)
        sfRenderWindow_drawText(window, set_ui->title, NULL);

    // Affiche les boutons
    sfRenderWindow_drawRectangleShape(window, set_ui->volume.rect, NULL);
    sfRenderWindow_drawText(window, set_ui->volume.text, NULL);

    sfRenderWindow_drawRectangleShape(window, set_ui->sensitivity.rect, NULL);
    sfRenderWindow_drawText(window, set_ui->sensitivity.text, NULL);

    sfRenderWindow_drawRectangleShape(window, set_ui->fullscreen.rect, NULL);
    sfRenderWindow_drawText(window, set_ui->fullscreen.text, NULL);

    sfRenderWindow_drawRectangleShape(window, set_ui->back.rect, NULL);
    sfRenderWindow_drawText(window, set_ui->back.text, NULL);
}

void wich_main_menu(game_t *game)
{
    sfRenderWindow_drawSprite(game->game_variable.window,
        game->ui.main_menu.background_s, NULL);
    if (game->ui.main_menu.selected_option == MAIN_OPTIONS)
        render_main_menu(game);
    if (game->ui.main_menu.selected_option == MAIN_OPTION_SETTINGS) {
        render_settings_menu(game);
    }
}

void wich_render(game_t *game)
{
    if (game->level > 0) {
        render_level(game);
    } else {
        wich_main_menu(game);
    }
}

void render(game_t *game)
{
    sfRenderWindow_clear(game->game_variable.window, sfBlack);
    wich_render(game);
    sfRenderWindow_display(game->game_variable.window);
}