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

static void init_title_and_quit(game_t *game, int size)
{
    sfVector2f scale = get_central_pos(game->game_variable.window, size, 0.6f);

    sfText_setCharacterSize(game->ui.main_menu.quit.text, size);
    sfRectangleShape_setPosition(game->ui.main_menu.quit.rect,
        (sfVector2f){scale.x * 2, scale.y});
    sfText_setPosition(game->ui.main_menu.quit.text,
        (sfVector2f){scale.x * 2, scale.y});
    init_text(&game->ui.main_menu.title, "Explore the Backroom",
        game->ui.font);
    sfText_setCharacterSize(game->ui.main_menu.title,
        size_scaled(game->game_variable.window));
    sfText_setPosition(game->ui.main_menu.title,
        get_central_pos(game->game_variable.window, size, 0.1f));
}

static void init_play_button(game_t *game, int size, sfVector2i rect)
{
    sfVector2f scale;

    game->ui.main_menu.play = create_button((sfVector2i){800, 400},
        rect, "Play", game);
    scale = get_central_pos(game->game_variable.window, size, 0.4f);
    sfText_setCharacterSize(game->ui.main_menu.play.text, size);
    sfText_setPosition(game->ui.main_menu.play.text,
        (sfVector2f){scale.x * 2, scale.y});
    sfRectangleShape_setPosition(game->ui.main_menu.play.rect,
        (sfVector2f){scale.x * 2, scale.y});
}

static void init_settings_button(game_t *game, int size, sfVector2i rect)
{
    sfVector2f scale;

    game->ui.main_menu.settings = create_button((sfVector2i){800, 600},
        rect, "Settings", game);
    scale = get_central_pos(game->game_variable.window, size, 0.5f);
    sfText_setCharacterSize(game->ui.main_menu.settings.text, size);
    sfRectangleShape_setPosition(game->ui.main_menu.settings.rect,
        (sfVector2f){scale.x * 2, scale.y});
    sfText_setPosition(game->ui.main_menu.settings.text,
        (sfVector2f){scale.x * 2, scale.y});
}
