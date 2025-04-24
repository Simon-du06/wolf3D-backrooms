/*
** EPITECH PROJECT, 2025
** check_event_button
** File description:
** check if the button is pressed and does the function associated
*/

#include "game.h"

static void back_to_main_menu(game_t *game)
{
    game->ui.settings_ui.selected_option = SETTINGS_IN;
    game->ui.main_menu.selected_option = MAIN_OPTIONS;
    game->ui.pause_menu_ui.selected = PAUSE_NORMAL;
}

static void open_volume_menu(game_t *game)
{
    game->ui.settings_ui.selected_option = SETTINGS_VOLUME;
}

static void open_sensitivity_menu(game_t *game)
{
    game->ui.settings_ui.selected_option = SETTINGS_SENSITIVITY;
}

static void open_resolution_menu(game_t *game)
{
    game->ui.settings_ui.selected_option = SETTINGS_RESOLUTION;
}

static void back_to_settings_menu(game_t *game)
{
    game->ui.settings_ui.selected_option = SETTINGS_IN;
}

int click_on_button_settings(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(
        game->game_variable.window);
    button_t *buttons[] = {&game->ui.settings_ui.volume,
        &game->ui.settings_ui.sensitivity, &game->ui.settings_ui.resolution,
        &game->ui.settings_ui.back, NULL};
    void (*ptr[])(game_t *) = {open_volume_menu, open_sensitivity_menu,
        open_resolution_menu, back_to_main_menu};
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
