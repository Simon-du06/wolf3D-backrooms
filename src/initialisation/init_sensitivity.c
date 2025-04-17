/*
** EPITECH PROJECT, 2025
** init_sensitivity
** File description:
** Sensitivity control initialization for Wolf3D (Backrooms)
*/

#include "game.h"

static void init_sensitivity_controls(sensitivity_ui_t *sens_ui, game_t *game,
    float panel_x, float panel_width, float panel_height, float title_y,
    unsigned int title_size)
{
    float btn_width = panel_width * 0.18f;
    float btn_height = panel_height * 0.32f;
    float btn_y = title_y + title_size + panel_height * 0.08f;
    float btn_minus_x = panel_x + panel_width * 0.18f;
    float btn_plus_x = panel_x + panel_width * 0.64f;

    sens_ui->minus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "-", game);
    sfRectangleShape_setSize(sens_ui->minus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(sens_ui->minus.rect,
        (sfVector2f){btn_minus_x, btn_y});
    sfText_setCharacterSize(sens_ui->minus.text, btn_height * 0.7f);
    sfText_setPosition(sens_ui->minus.text,
        (sfVector2f){btn_minus_x + btn_width/4, btn_y});

    sens_ui->plus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "+", game);
    sfRectangleShape_setSize(sens_ui->plus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(sens_ui->plus.rect,
        (sfVector2f){btn_plus_x, btn_y});
    sfText_setCharacterSize(sens_ui->plus.text, btn_height * 0.7f);
    sfText_setPosition(sens_ui->plus.text,
        (sfVector2f){btn_plus_x + btn_width/4, btn_y});
}

static void init_sensitivity_value(sensitivity_ui_t *sens_ui, sfFont *font,
    float panel_x, float panel_width, float panel_height, float title_y,
    unsigned int title_size)
{
    float btn_height = panel_height * 0.32f;
    float btn_y = title_y + title_size + panel_height * 0.08f;

    init_text(&sens_ui->value_text, "1.0", font);
    sfText_setCharacterSize(sens_ui->value_text, btn_height * 0.7f);
    sfFloatRect val_bounds = sfText_getLocalBounds(sens_ui->value_text);
    float val_x = panel_x + (panel_width - val_bounds.width) / 2.0f
        - val_bounds.left;
    float val_y = btn_y + btn_height * 0.1f;
    sfText_setPosition(sens_ui->value_text, (sfVector2f){val_x, val_y});
}

void init_sensitivity_menu(game_t *game)
{
    sensitivity_ui_t *sens_ui = &game->ui.sensitivity_ui;
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.25f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;
    float title_y = panel_y + panel_height * 0.10f;
    unsigned int title_size = win_size.y / 24;

    setup_panel(&sens_ui->panel, win_size, 0.3f, 0.25f);
    setup_title(&sens_ui->title, "Sensitivity", game->ui.font, win_size,
        title_y, 24);
    init_sensitivity_controls(sens_ui, game, panel_x, panel_width, panel_height,
        title_y, title_size);
    init_sensitivity_value(sens_ui, game->ui.font, panel_x, panel_width,
        panel_height, title_y, title_size);
}
