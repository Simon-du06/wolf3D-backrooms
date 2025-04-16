/*
** EPITECH PROJECT, 2025
** check_event_button
** File description:
** check if the button is pressed and does the function associated
*/

#include "game.h"

static void start_game(game_t *game)
{
    // game->ui.main_menu.is_visible = false;
    // game->level = LEVEL_1;
    // game->ui.inventory_ui.is_visible = true;
    // game->ui.pause_menu_ui.is_active = false;
    // game->ui.objective_ui.is_visible = true;
    // game->ui.settings_ui.is_visible = false;

}

static void open_settings(game_t *game)
{
    game->ui.main_menu.selected_option = MAIN_OPTION_SETTINGS;
}

static void quit_game(game_t *game)
{
    sfRenderWindow_close(game->game_variable.window);
}

static void back_to_main_menu(game_t *game)
{
    game->ui.main_menu.selected_option = MAIN_OPTIONS;
}

int main_menu_button(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(game->game_variable.window);
    button_t *buttons[] = {&game->ui.main_menu.play, &game->ui.main_menu.settings,
        &game->ui.main_menu.quit, NULL};
    void (*ptr[])(game_t *) = {start_game, open_settings, quit_game};
    sfFloatRect button_bounds;

    for (int i = 0; buttons[i]; i++) {
        button_bounds = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
        if (sfFloatRect_contains(&button_bounds, mouse_pos.x, mouse_pos.y)) {
            sfMusic_play(game->sound_effects.click);
            ptr[i](game);
            return 1;
        }
    }
    return 0;
}

static int click_on_button_settings(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(game->game_variable.window);
    button_t *buttons[] = {&game->ui.settings_ui.volume, &game->ui.settings_ui.sensitivity,
        &game->ui.settings_ui.fullscreen, &game->ui.settings_ui.back, NULL};
    void (*ptr[])(game_t *) = {back_to_main_menu, back_to_main_menu, back_to_main_menu, back_to_main_menu};

    for (int i = 0; buttons[i]; i++) {
        sfFloatRect button_bounds = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
        if (sfFloatRect_contains(&button_bounds, mouse_pos.x, mouse_pos.y)) {
            sfMusic_play(game->sound_effects.click);
            ptr[i](game);
            return 1;
        }
    }
    return 0;
}

int click_on_button(game_t *game)
{
    if (game->level == MAIN_MENU) {
        if (game->ui.main_menu.selected_option == MAIN_OPTIONS
            && main_menu_button(game)) {
            return 1;
        }
        if (game->ui.main_menu.selected_option == MAIN_OPTION_SETTINGS
            && click_on_button_settings(game)) {
            return 1;
        }
    }
    return 0;
}
