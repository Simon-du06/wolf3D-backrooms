/*
** EPITECH PROJECT, 2025
** init_menus
** File description:
** Menu initialization functions for Wolf3D (Backrooms)
*/

#include "game.h"

static void init_resolution_buttons(resolution_ui_t *res_ui,
    game_t *game, panel_info_t *info)
{
    float first_btn_y = info->title_y
    + info->title_size + info->height * 0.08f;
    float btn_height = info->height * 0.18f;
    float space = btn_height + info->height * 0.06f;

    res_ui->res_1920 = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "1920x1080", game);
    sfText_setCharacterSize(res_ui->res_1920.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &res_ui->res_1920,
        first_btn_y);
    res_ui->res_800 = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "800x600", game);
    sfText_setCharacterSize(res_ui->res_800.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &res_ui->res_800,
        first_btn_y + space);
}

void init_resolution_menu(game_t *game)
{
    resolution_ui_t *res_ui = &game->ui.resolution_ui;
    panel_info_t panel_info = create_panel_info(game,
        (sfVector2f) {0.3f, 0.3f}, "Resolution", 22);

    setup_panel(&res_ui->panel, &panel_info);
    setup_title(&res_ui->title, &panel_info);
    init_resolution_buttons(res_ui, game, &panel_info);
}

static void init_volume_button(settings_ui_t *set_ui, game_t *game,
    panel_info_t *info, float button_y)
{
    float btn_height = info->height * 0.12f;

    set_ui->volume = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Volume", game);
    sfText_setCharacterSize(set_ui->volume.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window,
        &set_ui->volume, button_y);
}

static void init_sensitivity_button(settings_ui_t *set_ui, game_t *game,
    panel_info_t *info, float button_y)
{
    float btn_height = info->height * 0.12f;

    set_ui->sensitivity = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Sensitivity", game);
    sfText_setCharacterSize(set_ui->sensitivity.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window,
        &set_ui->sensitivity, button_y);
}

static void init_resolution_button(settings_ui_t *set_ui, game_t *game,
    panel_info_t *info, float button_y)
{
    float btn_height = info->height * 0.12f;

    set_ui->resolution = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Resolution", game);
    sfText_setCharacterSize(set_ui->resolution.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window,
        &set_ui->resolution, button_y);
}

static void init_back_button(settings_ui_t *set_ui, game_t *game,
    panel_info_t *info, float button_y)
{
    float btn_height = info->height * 0.12f;

    set_ui->back = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Back", game);
    sfText_setCharacterSize(set_ui->back.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window,
        &set_ui->back, button_y);
}

static void init_settings_buttons(settings_ui_t *set_ui,
    game_t *game, panel_info_t *info)
{
    float btn_height = info->height * 0.12f;
    float first_btn_y = info->title_y +
        info->title_size + info->height * 0.08f;
    float space = btn_height + info->height * 0.04f;

    init_volume_button(set_ui, game, info, first_btn_y);
    init_sensitivity_button(set_ui, game, info, first_btn_y + space);
    init_resolution_button(set_ui, game, info, first_btn_y + 2 * space);
    init_back_button(set_ui, game, info, first_btn_y + 3 * space);
}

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

// static void init_some_button(game_t *game)
// {
//     int size = size_scaled(game->game_variable.window) / 2;
//     sfVector2i rect = get_size_rect(game->game_variable.window, 230, 60);

//     init_play_button(game, size, rect);
//     init_settings_button(game, size, rect);
// }
