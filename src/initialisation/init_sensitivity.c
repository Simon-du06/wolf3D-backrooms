/*
** EPITECH PROJECT, 2025
** init_sensitivity
** File description:
** Sensitivity control initialization for Wolf3D (Backrooms)
*/

#include "game.h"

static void init_sensitivity_minus_button(sensitivity_ui_t *sens_ui,
    game_t *game, panel_info_t *info, float btn_y)
{
    float btn_width = info->width * 0.18f;
    float btn_height = info->height * 0.22f;
    float btn_minus_x = info->x + info->width * 0.18f;

    sens_ui->minus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "-", game);
    sfRectangleShape_setSize(sens_ui->minus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(sens_ui->minus.rect,
        (sfVector2f){btn_minus_x, btn_y});
    sfText_setCharacterSize(sens_ui->minus.text, btn_height * 0.7f);
    sfText_setPosition(sens_ui->minus.text,
        (sfVector2f){btn_minus_x + btn_width / 4, btn_y});
}

static void init_sensitivity_plus_button(sensitivity_ui_t *sens_ui,
    game_t *game, panel_info_t *info, float btn_y)
{
    float btn_width = info->width * 0.18f;
    float btn_height = info->height * 0.22f;
    float btn_plus_x = info->x + info->width * 0.64f;

    sens_ui->plus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "+", game);
    sfRectangleShape_setSize(sens_ui->plus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(sens_ui->plus.rect,
        (sfVector2f){btn_plus_x, btn_y});
    sfText_setCharacterSize(sens_ui->plus.text, btn_height * 0.7f);
    sfText_setPosition(sens_ui->plus.text,
        (sfVector2f){btn_plus_x + btn_width / 4, btn_y});
}

static void init_sensitivity_controls(sensitivity_ui_t *sens_ui,
    game_t *game, panel_info_t *info)
{
    float btn_y = info->title_y + info->title_size + info->height * 0.10f;

    init_sensitivity_minus_button(sens_ui, game, info, btn_y);
    init_sensitivity_plus_button(sens_ui, game, info, btn_y);
}

static void init_sensitivity_value(sensitivity_ui_t *sens_ui,
    panel_info_t *info)
{
    float btn_height = info->height * 0.32f;
    float btn_y = info->title_y + info->title_size + info->height * 0.08f;
    sfFloatRect val_bounds;
    float val_x;
    float val_y;

    init_text(&sens_ui->value_text, "1.0", info->font);
    sfText_setCharacterSize(sens_ui->value_text, btn_height * 0.5f);
    val_bounds = sfText_getLocalBounds(sens_ui->value_text);
    val_x = info->x + (info->width - val_bounds.size.x) / 2.0f
        - val_bounds.position.x;
    val_y = btn_y + btn_height * 0.1f;
    sfText_setPosition(sens_ui->value_text, (sfVector2f){val_x, val_y});
}

static void init_sensitivity_back_button(sensitivity_ui_t *sens_ui,
    game_t *game, panel_info_t *info)
{
    float btn_y = info->title_y + info->title_size + info->height * 0.5f;

    sens_ui->back = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Back", game);
    sfText_setCharacterSize(sens_ui->back.text, info->height * 0.12f * 0.5f);
    center_button_rect(game->game_variable.window, &sens_ui->back, btn_y);
}

void init_sensitivity_menu(game_t *game)
{
    sensitivity_ui_t *sens_ui = &game->ui.sensitivity_ui;
    panel_info_t panel_info = create_panel_info(game,
        (sfVector2f){0.3f, 0.35f}, "Sensitivity", 24);

    setup_panel(&sens_ui->panel, &panel_info);
    setup_title(&sens_ui->title, &panel_info);
    init_sensitivity_controls(sens_ui, game, &panel_info);
    init_sensitivity_value(sens_ui, &panel_info);
    init_sensitivity_back_button(sens_ui, game, &panel_info);
}
