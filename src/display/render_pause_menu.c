/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

void render_pause_normal(game_t *game)
{
    sfRenderWindow *window = game->game_variable.window;
    pause_menu_t *pause_ui = &game->ui.pause_menu_ui;
    objective_ui_t *obj_ui = &pause_ui->objective_ui;

    sfRenderWindow_drawRectangleShape(window, obj_ui->panel, NULL);
    sfRenderWindow_drawText(window, obj_ui->title, NULL);
    sfRenderWindow_drawRectangleShape(window, pause_ui->resume.rect, NULL);
    sfRenderWindow_drawText(window, pause_ui->resume.text, NULL);
    sfRenderWindow_drawRectangleShape(window, pause_ui->objective.rect, NULL);
    sfRenderWindow_drawText(window, pause_ui->objective.text, NULL);
    sfRenderWindow_drawRectangleShape(window, pause_ui->settings.rect, NULL);
    sfRenderWindow_drawText(window, pause_ui->settings.text, NULL);
    sfRenderWindow_drawRectangleShape(window, pause_ui->quit.rect, NULL);
    sfRenderWindow_drawText(window, pause_ui->quit.text, NULL);
}

void render_pause_obj(game_t *game)
{
    sfRenderWindow *window = game->game_variable.window;
    objective_ui_t *obj_ui = &game->ui.pause_menu_ui.objective_ui;

    sfRenderWindow_drawRectangleShape(window, obj_ui->panel, NULL);
    sfRenderWindow_drawText(window, obj_ui->title, NULL);
    if (obj_ui->chapter_text)
        sfRenderWindow_drawText(window, obj_ui->chapter_text, NULL);
    if (obj_ui->objective_label)
        sfRenderWindow_drawText(window, obj_ui->objective_label, NULL);
    if (obj_ui->objective_text)
        sfRenderWindow_drawText(window, obj_ui->objective_text, NULL);
    sfRenderWindow_drawRectangleShape(window, obj_ui->back.rect, NULL);
    sfRenderWindow_drawText(window, obj_ui->back.text, NULL);
}

void render_pause_menu(game_t *game)
{
    switch (game->ui.pause_menu_ui.selected) {
    case PAUSE_NORMAL:
        render_pause_normal(game);
        break;
    case PAUSE_OPTION_OBJECTIVES:
        render_pause_obj(game);
        break;
    case PAUSE_OPTION_SETTINGS:
        wich_settings_menu(game);
        break;
    default:
        break;
    }
}
