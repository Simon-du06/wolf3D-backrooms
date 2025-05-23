/*
** EPITECH PROJECT, 2025
** init_menus
** File description:
** Menu initialization functions for Wolf3D (Backrooms)
*/

#include "game.h"

void init_settings_ui(game_t *game)
{
    settings_ui_t *set_ui = &game->ui.settings_ui;
    panel_info_t panel_info = create_panel_info(game,
        (sfVector2f) {0.4f, 0.6f}, "Settings", 18);

    setup_panel(&set_ui->panel, &panel_info);
    setup_title(&set_ui->title, &panel_info);
    init_settings_buttons(set_ui, game, &panel_info);
}
