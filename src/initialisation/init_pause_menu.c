/*
** EPITECH PROJECT, 2025
** init_pause_menu
** File description:
** Pause menu initialization for Wolf3D (Backrooms)
*/

#include "game.h"

static void init_resume_button(pause_menu_t *pause_ui, game_t *game,
    panel_info_t *info, float first_btn_y)
{
    float btn_height = info->height * 0.12f;

    pause_ui->resume = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Resume", game);
    sfText_setCharacterSize(pause_ui->resume.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window,
        &pause_ui->resume, first_btn_y);
}

static void init_objective_button(pause_menu_t *pause_ui, game_t *game,
    panel_info_t *info, float btn_y)
{
    float btn_height = info->height * 0.12f;

    pause_ui->objective = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Objectives", game);
    sfText_setCharacterSize(pause_ui->objective.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window,
        &pause_ui->objective, btn_y);
}

static void init_settings_button(pause_menu_t *pause_ui, game_t *game,
    panel_info_t *info, float btn_y)
{
    float btn_height = info->height * 0.12f;

    pause_ui->settings = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Settings", game);
    sfText_setCharacterSize(pause_ui->settings.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &pause_ui->settings, btn_y);
}

static void init_quit_button(pause_menu_t *pause_ui, game_t *game,
    panel_info_t *info, float btn_y)
{
    float btn_height = info->height * 0.12f;

    pause_ui->quit = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Quit Game", game);
    sfText_setCharacterSize(pause_ui->quit.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &pause_ui->quit, btn_y);
}

static void init_pause_buttons(pause_menu_t *pause_ui, game_t *game,
    panel_info_t *info)
{
    float btn_height = info->height * 0.12f;
    float first_btn_y = info->title_y + info->title_size
        + info->height * 0.08f;
    float space = btn_height + info->height * 0.04f;

    init_resume_button(pause_ui, game, info, first_btn_y);
    init_objective_button(pause_ui, game, info, first_btn_y + space);
    init_settings_button(pause_ui, game, info, first_btn_y + 2 * space);
    init_quit_button(pause_ui, game, info, first_btn_y + 3 * space);
}

void init_pause_menu_ui(game_t *game)
{
    pause_menu_t *pause_ui = &game->ui.pause_menu_ui;
    panel_info_t panel_info = create_panel_info(game,
        (sfVector2f){0.5f, 0.7f}, "PAUSE GAME", 16);

    setup_panel(&game->ui.pause_menu_ui.objective_ui.panel, &panel_info);
    setup_title(&game->ui.pause_menu_ui.objective_ui.title, &panel_info);
    init_pause_buttons(pause_ui, game, &panel_info);
}

void init_pause_menu(game_t *game)
{
    game->ui.pause_menu_ui.selected = PAUSE_NORMAL;
    init_pause_menu_ui(game);
    init_objective_ui(game);
}
