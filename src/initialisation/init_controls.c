/*
** EPITECH PROJECT, 2025
** init_controls
** File description:
** Control initialization functions for Wolf3D (Backrooms)
*/

#include "game.h"

static void init_volume_music_controls(volume_ui_t *vol_ui, game_t *game,
    float panel_x, float panel_width, float btn_y, float btn_height)
{
    float btn_width = panel_width * 0.18f;
    float btn_minus_x = panel_x + panel_width * 0.18f;
    float btn_plus_x = panel_x + panel_width * 0.64f;

    vol_ui->minus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "-", game);
    sfRectangleShape_setSize(vol_ui->minus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->minus.rect,
        (sfVector2f){btn_minus_x, btn_y});
    sfText_setCharacterSize(vol_ui->minus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->minus.text,
        (sfVector2f){btn_minus_x + btn_width/4, btn_y});

    vol_ui->plus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "+", game);
    sfRectangleShape_setSize(vol_ui->plus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->plus.rect,
        (sfVector2f){btn_plus_x, btn_y});
    sfText_setCharacterSize(vol_ui->plus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->plus.text,
        (sfVector2f){btn_plus_x + btn_width/4, btn_y});
}

static void init_volume_music_value(volume_ui_t *vol_ui, sfFont *font,
    float panel_x, float panel_width, float btn_y, float btn_height)
{
    init_text(&vol_ui->value_text, "100", font);
    sfText_setCharacterSize(vol_ui->value_text, btn_height * 0.7f);
    sfFloatRect val_bounds = sfText_getLocalBounds(vol_ui->value_text);
    float val_x = panel_x + (panel_width - val_bounds.width) / 2.0f
        - val_bounds.left;
    float val_y = btn_y + btn_height * 0.1f;

    sfText_setPosition(vol_ui->value_text, (sfVector2f){val_x, val_y});
}

static void init_volume_sfx_controls(volume_ui_t *vol_ui, game_t *game,
    float panel_x, float panel_width, float sfx_btn_y, float btn_height)
{
    float btn_width = panel_width * 0.18f;
    float btn_minus_x = panel_x + panel_width * 0.18f;
    float btn_plus_x = panel_x + panel_width * 0.64f;

    vol_ui->sfx_minus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "-", game);
    sfRectangleShape_setSize(vol_ui->sfx_minus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->sfx_minus.rect,
        (sfVector2f){btn_minus_x, sfx_btn_y});
    sfText_setCharacterSize(vol_ui->sfx_minus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->sfx_minus.text,
        (sfVector2f){btn_minus_x + btn_width/4, sfx_btn_y});

    vol_ui->sfx_plus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "+", game);
    sfRectangleShape_setSize(vol_ui->sfx_plus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->sfx_plus.rect,
        (sfVector2f){btn_plus_x, sfx_btn_y});
    sfText_setCharacterSize(vol_ui->sfx_plus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->sfx_plus.text,
        (sfVector2f){btn_plus_x + btn_width/4, sfx_btn_y});
}

static void init_volume_sfx_value(volume_ui_t *vol_ui, sfFont *font,
    float panel_x, float panel_width, float sfx_btn_y, float btn_height)
{
    init_text(&vol_ui->sfx_value_text, "100", font);
    sfText_setCharacterSize(vol_ui->sfx_value_text, btn_height * 0.7f);
    sfFloatRect sfx_val_bounds = sfText_getLocalBounds(vol_ui->sfx_value_text);
    float sfx_val_x = panel_x + (panel_width - sfx_val_bounds.width) / 2.0f
        - sfx_val_bounds.left;
    float sfx_val_y = sfx_btn_y + btn_height * 0.1f;

    sfText_setPosition(vol_ui->sfx_value_text,
        (sfVector2f){sfx_val_x, sfx_val_y});
}

static void init_sfx_label(volume_ui_t *vol_ui, float panel_x, float panel_width,
    float sfx_label_y, float btn_height, sfFont *font, sfFloatRect *bounds)
{
    init_text(&vol_ui->sfx_label, "Volume SFX", font);
    sfText_setCharacterSize(vol_ui->sfx_label, btn_height * 0.7f);
    *bounds = sfText_getLocalBounds(vol_ui->sfx_label);
    float sfx_label_x = panel_x + (panel_width - bounds->width) / 2.0f
        - bounds->left;

    sfText_setPosition(vol_ui->sfx_label, 
        (sfVector2f){sfx_label_x, sfx_label_y});
}

static void setup_volume_panel_and_title(volume_ui_t *vol_ui, game_t *game,
    sfVector2u win_size, float title_y)
{
    setup_panel(&vol_ui->panel, win_size, 0.3f, 0.38f);
    setup_title(&vol_ui->title, "Volume", game->ui.font, win_size, title_y, 24);
}

void init_volume_menu(game_t *game)
{
    volume_ui_t *vol_ui = &game->ui.volume_ui;
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.38f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;
    float title_y = panel_y + panel_height * 0.07f;
    float btn_height = panel_height * 0.16f;
    float btn_y = title_y + win_size.y / 24 + panel_height * 0.05f;
    float val_y = btn_y + btn_height * 0.1f;
    float sfx_label_y = val_y + btn_height + panel_height * 0.04f;
    sfFloatRect sfx_label_bounds;
    float sfx_btn_y;

    setup_volume_panel_and_title(vol_ui, game, win_size, title_y);
    init_volume_music_controls(vol_ui, game, panel_x, panel_width, btn_y,
        btn_height);
    init_volume_music_value(vol_ui, game->ui.font, panel_x, panel_width, btn_y,
        btn_height);
    init_sfx_label(vol_ui, panel_x, panel_width, sfx_label_y, btn_height,
        game->ui.font, &sfx_label_bounds);
    sfx_btn_y = sfx_label_y + sfx_label_bounds.height + panel_height * 0.06f;
    init_volume_sfx_controls(vol_ui, game, panel_x, panel_width, sfx_btn_y,
        btn_height);
    init_volume_sfx_value(vol_ui, game->ui.font, panel_x, panel_width,
        sfx_btn_y, btn_height);
}
