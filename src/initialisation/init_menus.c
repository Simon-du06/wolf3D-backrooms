/*
** EPITECH PROJECT, 2025
** init_menus
** File description:
** Menu initialization functions for Wolf3D (Backrooms)
*/

#include "game.h"

static void init_resolution_buttons(resolution_ui_t *res_ui, game_t *game,
    float first_btn_y, float space)
{
    res_ui->res_1920 = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "1920x1080", game);
    sfText_setCharacterSize(res_ui->res_1920.text,
        sfRenderWindow_getSize(game->game_variable.window).y * 0.3f * 0.18f * 0.5f);
    center_button_rect(game->game_variable.window, &res_ui->res_1920, first_btn_y);

    res_ui->res_800 = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "800x600", game);
    sfText_setCharacterSize(res_ui->res_800.text,
        sfRenderWindow_getSize(game->game_variable.window).y * 0.3f * 0.18f * 0.5f);
    center_button_rect(game->game_variable.window, &res_ui->res_800,
        first_btn_y + space);
}

void init_resolution_menu(game_t *game)
{
    resolution_ui_t *res_ui = &game->ui.resolution_ui;
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);
    float panel_height = win_size.y * 0.3f;
    float panel_y = (win_size.y - panel_height) / 2.0f;
    float title_y = panel_y + panel_height * 0.08f;
    float first_btn_y = title_y + win_size.y / 22 + panel_height * 0.08f;
    float space = panel_height * 0.18f + panel_height * 0.06f;

    setup_panel(&res_ui->panel, win_size, 0.3f, 0.3f);
    setup_title(&res_ui->title, "Resolution", game->ui.font, win_size,
        title_y, 22);
    init_resolution_buttons(res_ui, game, first_btn_y, space);
}

static void init_settings_buttons(settings_ui_t *set_ui, game_t *game,
    float first_btn_y, float space, float btn_height)
{
    set_ui->volume = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Volume", game);
    sfText_setCharacterSize(set_ui->volume.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->volume, first_btn_y);

    set_ui->sensitivity = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Sensitivity", game);
    sfText_setCharacterSize(set_ui->sensitivity.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->sensitivity,
        first_btn_y + space);

    set_ui->resolution = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Fullscreen", game);
    sfText_setCharacterSize(set_ui->resolution.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->resolution,
        first_btn_y + 2 * space);

    set_ui->back = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Back", game);
    sfText_setCharacterSize(set_ui->back.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->back,
        first_btn_y + 3 * space);
}

void init_settings_ui(game_t *game)
{
    settings_ui_t *set_ui = &game->ui.settings_ui;
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);
    float panel_width = win_size.x * 0.4f;
    float panel_height = win_size.y * 0.6f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;
    float title_y = panel_y + panel_height * 0.08f;
    unsigned int title_size = win_size.y / 18;
    float btn_height = panel_height * 0.12f;
    float first_btn_y = title_y + title_size + panel_height * 0.08f;
    float space = btn_height + panel_height * 0.04f;

    setup_panel(&set_ui->panel, win_size, 0.4f, 0.6f);
    setup_title(&set_ui->title, "Settings", game->ui.font, win_size,
        title_y, 18);
    init_settings_buttons(set_ui, game, first_btn_y, space, btn_height);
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

// static void init_other_button(game_t *game)
// {
//     int size = size_scaled(game->game_variable.window) / 2;
//     sfVector2i rect = get_size_rect(game->game_variable.window, 230, 60);

//     game->ui.main_menu.quit = create_button((sfVector2i){800, 800}, rect,
//         "Quit", game);
//     init_title_and_quit(game, size);
// }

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
