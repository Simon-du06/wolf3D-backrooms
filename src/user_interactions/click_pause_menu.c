/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

static void resume(game_t *game)
{
    game->is_in_pause = false;
    stop_or_resume_clock(game, 1);
}

static void open_ojb(game_t *game)
{
    game->ui.pause_menu_ui.selected = PAUSE_OPTION_OBJECTIVES;
}

static void open_set(game_t *game)
{
    game->ui.pause_menu_ui.selected = PAUSE_OPTION_SETTINGS;
}

void check_click_from_pause(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(
        game->game_variable.window);
    button_t *buttons[] = {&game->ui.pause_menu_ui.resume,
        &game->ui.pause_menu_ui.objective, &game->ui.pause_menu_ui.settings,
        &game->ui.pause_menu_ui.quit, NULL};
    void (*ptr[])(game_t *) = {resume, open_ojb, open_set, quit_game};
    sfFloatRect button_bounds;

    for (int i = 0; buttons[i]; i++) {
        button_bounds = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
        if (sfFloatRect_contains(&button_bounds,
            (sfVector2f){mouse_pos.x, mouse_pos.y})) {
            sfMusic_play(game->sound_effects.click);
            ptr[i](game);
            return;
        }
    }
    return;
}

void check_click_from_obj(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(
        game->game_variable.window);
    sfFloatRect button_bounds = sfRectangleShape_getGlobalBounds
    (game->ui.pause_menu_ui.objective_ui.back.rect);

    if (sfFloatRect_contains(&button_bounds,
        (sfVector2f){mouse_pos.x, mouse_pos.y})) {
        sfMusic_play(game->sound_effects.click);
        game->ui.pause_menu_ui.selected = PAUSE_NORMAL;
    }
}

static void check_click_from_inv(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(
        game->game_variable.window);
    sfFloatRect button_bounds;

    for (int i = 0; i < 15; i++) {
        button_bounds = sfRectangleShape_getGlobalBounds(
            game->ui.inventory_ui.all_inv[i].rect);
        if (sfFloatRect_contains(&button_bounds,
            (sfVector2f){mouse_pos.x, mouse_pos.y})) {
            sfMusic_play(game->sound_effects.click);
            game->ui.inventory_ui.selected_id
            = game->ui.inventory_ui.ui_items[i].id;
            return;
        }
    }
}

void check_click_pause(game_t *game)
{
    if (game->is_in_pause == true) {
        if (game->ui.pause_menu_ui.selected == PAUSE_NORMAL) {
            check_click_from_pause(game);
            return;
        }
        if (game->ui.pause_menu_ui.selected == PAUSE_OPTION_OBJECTIVES) {
            check_click_from_obj(game);
            return;
        }
        if (game->ui.pause_menu_ui.selected == PAUSE_OPTION_SETTINGS) {
            which_settings_menu(game);
            return;
        }
    }
    if (game->ui.inventory_ui.is_visible) {
        check_click_from_inv(game);
    }
}
