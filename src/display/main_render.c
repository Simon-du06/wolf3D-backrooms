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

    sfRenderWindow_drawRectangleShape(window, set_ui->resolution.rect, NULL);
    sfRenderWindow_drawText(window, set_ui->resolution.text, NULL);

    sfRenderWindow_drawRectangleShape(window, set_ui->back.rect, NULL);
    sfRenderWindow_drawText(window, set_ui->back.text, NULL);
}

void render_resolution_menu(game_t *game)
{
    sfRenderWindow *window = game->game_variable.window;
    resolution_ui_t *res_ui = &game->ui.resolution_ui;

    if (res_ui->panel)
        sfRenderWindow_drawRectangleShape(window, res_ui->panel, NULL);
    if (res_ui->title)
        sfRenderWindow_drawText(window, res_ui->title, NULL);

    sfRenderWindow_drawRectangleShape(window, res_ui->res_1920.rect, NULL);
    sfRenderWindow_drawText(window, res_ui->res_1920.text, NULL);

    sfRenderWindow_drawRectangleShape(window, res_ui->res_800.rect, NULL);
    sfRenderWindow_drawText(window, res_ui->res_800.text, NULL);
}

void render_volume_menu(game_t *game)
{
    sfRenderWindow *window = game->game_variable.window;
    volume_ui_t *vol_ui = &game->ui.volume_ui;

    if (vol_ui->panel)
        sfRenderWindow_drawRectangleShape(window, vol_ui->panel, NULL);
    if (vol_ui->title)
        sfRenderWindow_drawText(window, vol_ui->title, NULL);
    if (vol_ui->sfx_label)
        sfRenderWindow_drawText(window, vol_ui->sfx_label, NULL);

    // Music volume
    sfRenderWindow_drawRectangleShape(window, vol_ui->minus.rect, NULL);
    sfRenderWindow_drawText(window, vol_ui->minus.text, NULL);
    sfRenderWindow_drawRectangleShape(window, vol_ui->plus.rect, NULL);
    sfRenderWindow_drawText(window, vol_ui->plus.text, NULL);
    if (vol_ui->value_text)
        sfRenderWindow_drawText(window, vol_ui->value_text, NULL);

    // SFX volume
    sfRenderWindow_drawRectangleShape(window, vol_ui->sfx_minus.rect, NULL);
    sfRenderWindow_drawText(window, vol_ui->sfx_minus.text, NULL);
    sfRenderWindow_drawRectangleShape(window, vol_ui->sfx_plus.rect, NULL);
    sfRenderWindow_drawText(window, vol_ui->sfx_plus.text, NULL);
    if (vol_ui->sfx_value_text)
        sfRenderWindow_drawText(window, vol_ui->sfx_value_text, NULL);
}

void render_sensitivity_menu(game_t *game)
{
    sfRenderWindow *window = game->game_variable.window;
    sensitivity_ui_t *sens_ui = &game->ui.sensitivity_ui;

    if (sens_ui->panel)
        sfRenderWindow_drawRectangleShape(window, sens_ui->panel, NULL);
    if (sens_ui->title)
        sfRenderWindow_drawText(window, sens_ui->title, NULL);

    sfRenderWindow_drawRectangleShape(window, sens_ui->minus.rect, NULL);
    sfRenderWindow_drawText(window, sens_ui->minus.text, NULL);

    sfRenderWindow_drawRectangleShape(window, sens_ui->plus.rect, NULL);
    sfRenderWindow_drawText(window, sens_ui->plus.text, NULL);

    if (sens_ui->value_text)
        sfRenderWindow_drawText(window, sens_ui->value_text, NULL);
}

static void wich_settings_menu(game_t *game)
{
    switch (game->ui.settings_ui.selected_option) {
    case SETTINGS_IN:
        render_settings_menu(game);
        return;
    case SETTINGS_VOLUME:
        render_volume_menu(game);
        return;
    case SETTINGS_SENSITIVITY:
        render_sensitivity_menu(game);
        return;
    case SETTINGS_RESOLUTION:
        render_resolution_menu(game);
        return;
    default:
        return;
    }
}

void wich_main_menu(game_t *game)
{
    sfRenderWindow_drawSprite(game->game_variable.window,
        game->ui.main_menu.background_s, NULL);
    if (game->ui.main_menu.selected_option == MAIN_OPTIONS)
        render_main_menu(game);
    if (game->ui.main_menu.selected_option == MAIN_OPTION_SETTINGS)
        wich_settings_menu(game);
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