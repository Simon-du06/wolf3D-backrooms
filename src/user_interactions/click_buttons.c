/*
** EPITECH PROJECT, 2025
** check_event_button
** File description:
** check if the button is pressed and does the function associated
*/

#include "game.h"
#include <stdio.h>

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

static void back_to_main_menu(game_t *game)
{
    game->ui.settings_ui.selected_option = SETTINGS_IN;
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
        &game->ui.settings_ui.resolution, &game->ui.settings_ui.back, NULL};
    void (*ptr[])(game_t *) = {open_volume_menu, open_sensitivity_menu, open_resolution_menu, back_to_main_menu};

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

static int click_on_button_volume(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(game->game_variable.window);
    button_t *buttons[] = {
        &game->ui.volume_ui.plus, &game->ui.volume_ui.minus,
        &game->ui.volume_ui.sfx_plus, &game->ui.volume_ui.sfx_minus, NULL
    };

    for (int i = 0; buttons[i]; i++) {
        sfFloatRect button_bounds = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
        if (sfFloatRect_contains(&button_bounds, mouse_pos.x, mouse_pos.y)) {
            if (i == 0 && game->settings.music_volume < 100)
                game->settings.music_volume += 5;
            if (i == 1 && game->settings.music_volume > 0)
                game->settings.music_volume -= 5;
            if (i == 2 && game->settings.sfx_volume < 100)
                game->settings.sfx_volume += 5;
            if (i == 3 && game->settings.sfx_volume > 0)
                game->settings.sfx_volume -= 5;

            char buffer[8];
            snprintf(buffer, sizeof(buffer), "%d", (int)game->settings.music_volume);
            sfText_setString(game->ui.volume_ui.value_text, buffer);

            snprintf(buffer, sizeof(buffer), "%d", (int)game->settings.sfx_volume);
            sfText_setString(game->ui.volume_ui.sfx_value_text, buffer);

            sfMusic_play(game->sound_effects.click);
            return 1;
        }
    }
    return 0;
}

static int click_on_button_sensitivity(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(game->game_variable.window);
    button_t *buttons[] = {&game->ui.sensitivity_ui.plus, &game->ui.sensitivity_ui.minus, NULL};

    for (int i = 0; buttons[i]; i++) {
        sfFloatRect button_bounds = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
        if (sfFloatRect_contains(&button_bounds, mouse_pos.x, mouse_pos.y)) {
            if (i == 0 && game->settings.mouse_sensitivity < 10.0f)
                game->settings.mouse_sensitivity += 0.1f;
            if (i == 1 && game->settings.mouse_sensitivity > 0.1f)
                game->settings.mouse_sensitivity -= 0.1f;
            char buffer[8];
            snprintf(buffer, sizeof(buffer), "%.1f", game->settings.mouse_sensitivity);
            sfText_setString(game->ui.sensitivity_ui.value_text, buffer);
            sfMusic_play(game->sound_effects.click);
            return 1;
        }
    }
    return 0;
}

static int click_on_button_resolution(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(game->game_variable.window);
    button_t *buttons[] = {&game->ui.resolution_ui.res_1920, &game->ui.resolution_ui.res_800, NULL};

    for (int i = 0; buttons[i]; i++) {
        sfFloatRect button_bounds = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
        if (sfFloatRect_contains(&button_bounds, mouse_pos.x, mouse_pos.y)) {
            if (i == 0) {
                //sfRenderWindow_setSize(game->game_variable.window, (sfVector2u){1920, 1080});
            } else if (i == 1) {
                //sfRenderWindow_setSize(game->game_variable.window, (sfVector2u){800, 600});
            }
            sfMusic_play(game->sound_effects.click);
            return 1;
        }
    }
    return 0;
}

static int wich_settings_menu(game_t *game)
{
    switch (game->ui.settings_ui.selected_option) {
        case SETTINGS_IN:
            return click_on_button_settings(game);
        case SETTINGS_VOLUME:
            return click_on_button_volume(game);
        case SETTINGS_SENSITIVITY:
            return click_on_button_sensitivity(game);
        case SETTINGS_RESOLUTION:
            return click_on_button_resolution(game);
        default:
            return 0;
    }
}

int click_on_button(game_t *game)
{
    if (game->level == MAIN_MENU) {
        if (game->ui.main_menu.selected_option == MAIN_OPTIONS
            && main_menu_button(game)) {
            return 1;
        }
        if (game->ui.main_menu.selected_option == MAIN_OPTION_SETTINGS
            && wich_settings_menu(game)) {
            return 1;
        }
    }
    return 0;
}
