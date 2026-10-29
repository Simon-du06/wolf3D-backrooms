/*
** EPITECH PROJECT, 2025
** init_pause_menu
** File description:
** Pause menu initialization for Wolf3D (Backrooms)
*/

#include "game.h"

static void init_objective_panel(objective_ui_t *obj_ui, panel_info_t *info)
{
    setup_panel(&obj_ui->panel, info);
    setup_title(&obj_ui->title, info);
}

static void set_pos_to_text(objective_ui_t *obj_ui,
    panel_info_t *info, float text_y)
{
    sfFloatRect text_bounds = sfText_getLocalBounds(obj_ui->chapter_text);
    float text_x = info->x + (info->width - text_bounds.size.x) / 2.0f
        - text_bounds.position.x;

    sfText_setPosition(obj_ui->chapter_text, (sfVector2f){text_x, text_y});
}

static void init_chapter_text(objective_ui_t *obj_ui,
    game_t *game, panel_info_t *info)
{
    float text_y = info->title_y + info->title_size + info->height * 0.08f;
    char *chapter_text = NULL;

    chapter_text = malloc(strlen("CHAPTER: ") +
        strlen(game->narrative.current_chapter) + 1);
    if (!chapter_text)
        return;
    sprintf(chapter_text, "CHAPTER: %s", game->narrative.current_chapter);
    init_text(&obj_ui->chapter_text, chapter_text, info->font);
    sfText_setCharacterSize(obj_ui->chapter_text, info->title_size * 0.7f);
    set_pos_to_text(obj_ui, info, text_y);
    free(chapter_text);
}

static void init_obj_label(objective_ui_t *obj_ui,
    panel_info_t *info, float label_y)
{
    sfFloatRect label_bounds;
    float label_x;

    init_text(&obj_ui->objective_label, "CURRENT OBJECTIVE:", info->font);
    label_bounds = sfText_getLocalBounds(obj_ui->objective_label);
    label_x = (info->x / 2) + (info->width - label_bounds.size.x) / 2.0f
        - label_bounds.position.x;
    sfText_setCharacterSize(obj_ui->objective_label, info->title_size * 0.7f);
    sfText_setPosition(obj_ui->objective_label,
        (sfVector2f){label_x, label_y});
}

static void init_objective_text(objective_ui_t *obj_ui,
    game_t *game, panel_info_t *info)
{
    float chapter_height = info->title_size * 0.7f;
    float label_y = info->title_y + info->title_size + info->height * 0.08f +
        chapter_height + info->height * 0.06f;
    float value_y = label_y + info->title_size * 0.6f;
    sfFloatRect text_bounds;
    float text_x;

    init_obj_label(obj_ui, info, label_y);
    init_text(&obj_ui->objective_text, game->narrative.objectif, info->font);
    sfText_setCharacterSize(obj_ui->objective_text, info->title_size * 0.7f);
    text_bounds = sfText_getLocalBounds(obj_ui->objective_text);
    text_x = info->x + (info->width - text_bounds.size.x) / 2.0f
        - text_bounds.position.x;
    sfText_setPosition(obj_ui->objective_text, (sfVector2f){text_x, value_y});
}

static void init_back_button(objective_ui_t *obj_ui,
    game_t *game, panel_info_t *info)
{
    float btn_height = info->height * 0.12f;
    float btn_y = info->y + info->height * 0.75f;

    obj_ui->back = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "Back", game);
    sfText_setCharacterSize(obj_ui->back.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &obj_ui->back, btn_y);
}

void init_objective_ui(game_t *game)
{
    objective_ui_t *obj_ui = &game->ui.pause_menu_ui.objective_ui;
    panel_info_t panel_info = create_panel_info(game,
        (sfVector2f){0.5f, 0.7f}, "OBJECTIVES", 16);

    init_objective_panel(obj_ui, &panel_info);
    init_chapter_text(obj_ui, game, &panel_info);
    init_objective_text(obj_ui, game, &panel_info);
    init_back_button(obj_ui, game, &panel_info);
}
