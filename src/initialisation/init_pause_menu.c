/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

void init_objective_ui(game_t *game)
{
    objective_ui_t *obj_ui = &game->ui.objective_ui;
    obj_ui->panel = sfRectangleShape_create();
    sfRectangleShape_setSize(obj_ui->panel, (sfVector2f){600, 400});
    sfRectangleShape_setFillColor(obj_ui->panel, sfColor_fromRGBA(0, 0, 0, 180));
    sfRectangleShape_setPosition(obj_ui->panel, (sfVector2f){100, 100});

    init_text(&obj_ui->title, "Objectives", game->ui.font);
    sfText_setPosition(obj_ui->title, (sfVector2f){120, 110});
    sfText_setCharacterSize(obj_ui->title, 32);
    obj_ui->is_visible = false;
}

// void init_settings_ui(game_t *game)
// {
//     settings_ui_t *set_ui = &game->ui.settings_ui;

//     set_ui->panel = sfRectangleShape_create();
//     sfRectangleShape_setSize(set_ui->panel, (sfVector2f){600, 400});
//     sfRectangleShape_setFillColor(set_ui->panel, sfColor_fromRGBA(50, 50, 50, 180));
//     sfRectangleShape_setPosition(set_ui->panel, (sfVector2f){100, 100});

//     init_text(&set_ui->title, "Settings", game->ui.font);
//     sfText_setCharacterSize(set_ui->title, 32);
//     sfText_setPosition(set_ui->title, (sfVector2f){120, 110});

//     set_ui->volume = create_button((sfVector2i){120, 160}, (sfVector2i){200, 40}, "Volume", game);
//     set_ui->sensitivity = create_button((sfVector2i){120, 220}, (sfVector2i){200, 40}, "Sensitivity", game);
//     set_ui->fullscreen = create_button((sfVector2i){120, 280}, (sfVector2i){200, 40}, "Fullscreen", game);
//     set_ui->back = create_button((sfVector2i){120, 360}, (sfVector2i){200, 40}, "Back", game);
//     set_ui->is_visible = false;
// }

void init_pause_menu_ui(game_t *game)
{
    game->ui.pause_menu_ui.selected = PAUSE_OPTION_RESUME;
    game->ui.pause_menu_ui.is_active = false;
}

void init_pause_menu(game_t *game)
{
    init_objective_ui(game);
    // init_settings_ui(game);
    init_pause_menu_ui(game);
}
