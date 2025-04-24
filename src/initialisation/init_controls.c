/*
** EPITECH PROJECT, 2025
** init_controls
** File description:
** Control initialization functions for Wolf3D (Backrooms)
*/

#include "game.h"

static void init_volume_minus_button(volume_ui_t *vol_ui, game_t *game,
    panel_info_t *info, float btn_y)
{
    float btn_width = info->width * 0.18f;
    float btn_height = info->height * 0.16f;
    float btn_minus_x = info->x + info->width * 0.18f;

    vol_ui->minus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "-", game);
    sfRectangleShape_setSize(vol_ui->minus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->minus.rect,
        (sfVector2f){btn_minus_x, btn_y});
    sfText_setCharacterSize(vol_ui->minus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->minus.text,
        (sfVector2f){btn_minus_x + btn_width / 4, btn_y});
}

static void init_volume_plus_button(volume_ui_t *vol_ui, game_t *game,
    panel_info_t *info, float btn_y)
{
    float btn_width = info->width * 0.18f;
    float btn_height = info->height * 0.16f;
    float btn_plus_x = info->x + info->width * 0.64f;

    vol_ui->plus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "+", game);
    sfRectangleShape_setSize(vol_ui->plus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->plus.rect,
        (sfVector2f){btn_plus_x, btn_y});
    sfText_setCharacterSize(vol_ui->plus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->plus.text,
        (sfVector2f){btn_plus_x + btn_width / 4, btn_y});
}

static void init_volume_music_controls(volume_ui_t *vol_ui,
    game_t *game, panel_info_t *info)
{
    float btn_y = info->title_y + info->title_size + info->height * 0.05f;

    init_volume_minus_button(vol_ui, game, info, btn_y);
    init_volume_plus_button(vol_ui, game, info, btn_y);
}

static void init_volume_music_value(volume_ui_t *vol_ui, panel_info_t *info)
{
    float btn_height = info->height * 0.16f;
    float btn_y = info->title_y + info->title_size + info->height * 0.05f;
    sfFloatRect val_bounds;
    float val_x;
    float val_y;

    init_text(&vol_ui->value_text, "100", info->font);
    sfText_setCharacterSize(vol_ui->value_text, btn_height * 0.7f);
    val_bounds = sfText_getLocalBounds(vol_ui->value_text);
    val_x = info->x + (info->width - val_bounds.width) / 2.0f
    - val_bounds.left;
    val_y = btn_y + btn_height * 0.1f;
    sfText_setPosition(vol_ui->value_text, (sfVector2f){val_x, val_y});
}

static void init_volume_sfx_minus_button(volume_ui_t *vol_ui, game_t *game,
    panel_info_t *info, float sfx_btn_y)
{
    float btn_width = info->width * 0.18f;
    float btn_height = info->height * 0.16f;
    float btn_minus_x = info->x + info->width * 0.18f;

    vol_ui->sfx_minus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "-", game);
    sfRectangleShape_setSize(vol_ui->sfx_minus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->sfx_minus.rect,
        (sfVector2f){btn_minus_x, sfx_btn_y});
    sfText_setCharacterSize(vol_ui->sfx_minus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->sfx_minus.text,
        (sfVector2f){btn_minus_x + btn_width / 4, sfx_btn_y});
}

static void init_volume_sfx_plus_button(volume_ui_t *vol_ui, game_t *game,
    panel_info_t *info, float sfx_btn_y)
{
    float btn_width = info->width * 0.18f;
    float btn_height = info->height * 0.16f;
    float btn_plus_x = info->x + info->width * 0.64f;

    vol_ui->sfx_plus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "+", game);
    sfRectangleShape_setSize(vol_ui->sfx_plus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->sfx_plus.rect,
        (sfVector2f){btn_plus_x, sfx_btn_y});
    sfText_setCharacterSize(vol_ui->sfx_plus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->sfx_plus.text,
        (sfVector2f){btn_plus_x + btn_width / 4, sfx_btn_y});
}

static void init_volume_sfx_value(volume_ui_t *vol_ui,
    panel_info_t *info, float sfx_btn_y)
{
    float btn_height = info->height * 0.16f;
    sfFloatRect sfx_val_bounds;
    float sfx_val_x;
    float sfx_val_y;

    init_text(&vol_ui->sfx_value_text, "100", info->font);
    sfText_setCharacterSize(vol_ui->sfx_value_text, btn_height * 0.7f);
    sfx_val_bounds = sfText_getLocalBounds(vol_ui->sfx_value_text);
    sfx_val_x = info->x + (info->width - sfx_val_bounds.width) / 2.0f
    - sfx_val_bounds.left;
    sfx_val_y = sfx_btn_y + btn_height * 0.1f;
    sfText_setPosition(vol_ui->sfx_value_text,
        (sfVector2f){sfx_val_x, sfx_val_y});
}

static void init_sfx_label(volume_ui_t *vol_ui, panel_info_t *info,
    float sfx_label_y, sfFloatRect *bounds)
{
    float btn_height = info->height * 0.16f;
    float sfx_label_x;

    init_text(&vol_ui->sfx_label, "Volume SFX", info->font);
    sfText_setCharacterSize(vol_ui->sfx_label, btn_height * 0.5f);
    *bounds = sfText_getLocalBounds(vol_ui->sfx_label);
    sfx_label_x = info->x + (info->width - bounds->width) / 2.0f -
        bounds->left;
    sfText_setPosition(vol_ui->sfx_label,
        (sfVector2f){sfx_label_x, sfx_label_y});
}

static void init_volume_sfx_controls(volume_ui_t *vol_ui, game_t *game,
    panel_info_t *info, float sfx_btn_y)
{
    init_volume_sfx_minus_button(vol_ui, game, info, sfx_btn_y);
    init_volume_sfx_plus_button(vol_ui, game, info, sfx_btn_y);
}

static void init_volume_back_button(volume_ui_t *vol_ui,
    game_t *game, panel_info_t *info)
{
    float btn_height = info->height * 0.12f;
    float back_y = info->y + info->height * 0.8f;

    vol_ui->back = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Back", game);
    sfText_setCharacterSize(vol_ui->back.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &vol_ui->back, back_y);
}

static void init_sfx(game_t *game, panel_info_t *panel_info)
{
    volume_ui_t *vol_ui = &game->ui.volume_ui;
    sfFloatRect sfx_label_bounds;
    float sfx_btn_y;
    float btn_height = (*panel_info).height * 0.16f;
    float btn_y = (*panel_info).title_y + (*panel_info).title_size
    + (*panel_info).height * 0.05f;
    float val_y = btn_y + btn_height * 0.1f;
    float sfx_label_y = val_y + btn_height + (*panel_info).height * 0.04f;

    init_sfx_label(vol_ui, panel_info, sfx_label_y, &sfx_label_bounds);
    sfx_btn_y = sfx_label_y + sfx_label_bounds.height +
    (*panel_info).height * 0.06f;
    init_volume_sfx_controls(vol_ui, game, panel_info, sfx_btn_y);
    init_volume_sfx_value(vol_ui, panel_info, sfx_btn_y);
}

void init_volume_menu(game_t *game)
{
    volume_ui_t *vol_ui = &game->ui.volume_ui;
    panel_info_t panel_info = create_panel_info(game,
        (sfVector2f){0.3f, 0.45f}, "Volume", 24);

    setup_panel(&vol_ui->panel, &panel_info);
    setup_title(&vol_ui->title, &panel_info);
    init_volume_music_controls(vol_ui, game, &panel_info);
    init_volume_music_value(vol_ui, &panel_info);
    init_volume_back_button(vol_ui, game, &panel_info);
    init_sfx(game, &panel_info);
}
