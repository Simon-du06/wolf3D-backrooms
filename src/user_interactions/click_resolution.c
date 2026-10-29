/*
** EPITECH PROJECT, 2025
** check_event_button
** File description:
** check if the button is pressed and does the function associated
*/

#include "game.h"

static void apply_resolution(game_t *game, sfVector2u new_size, int i)
{
    if (i == 2) {
        game->ui.settings_ui.selected_option = SETTINGS_IN;
        return;
    }
    if (i == 0)
        new_size = (sfVector2u){1920, 1080};
    else if (i == 1)
        new_size = (sfVector2u){800, 600};
    sfRenderWindow_destroy(game->game_variable.window);
    sfView_destroy(game->game_variable.view);
    game->game_variable.window = init_window(new_size.x, new_size.y, "wolf3d");
    game->game_variable.size_window = sfRenderWindow_getSize(
        game->game_variable.window);
    game->game_variable.view = sfView_createFromRect((sfFloatRect){{0, 0},
    {game->game_variable.size_window.x, game->game_variable.size_window.y}});
    destroy_all_ui_menus(game);
    init_ui(game);
    update_floor_ceiling_rect(game);
}

int click_on_button_resolution(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(
        game->game_variable.window);
    button_t *buttons[] = {&game->ui.resolution_ui.res_1920,
        &game->ui.resolution_ui.res_800, &game->ui.resolution_ui.back, NULL};
    sfVector2u new_size = {0, 0};
    sfFloatRect button_bounds;

    for (int i = 0; buttons[i]; i++) {
        button_bounds = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
        if (sfFloatRect_contains(&button_bounds,
            (sfVector2f){mouse_pos.x, mouse_pos.y})) {
            apply_resolution(game, new_size, i);
            sfMusic_play(game->sound_effects.click);
            return 1;
        }
    }
    return 0;
}

static void update_sensitivity_value(game_t *game, int i)
{
    char buffer[8];

    if (i == 2) {
        game->ui.settings_ui.selected_option = SETTINGS_IN;
        return;
    }
    if (i == 0 && game->settings.mouse_sensitivity < 10.0f)
        game->settings.mouse_sensitivity += 0.1f;
    if (i == 1 && game->settings.mouse_sensitivity > 0.1f)
        game->settings.mouse_sensitivity -= 0.1f;
    snprintf(buffer, sizeof(buffer), "%.1f", game->settings.mouse_sensitivity);
    sfText_setString(game->ui.sensitivity_ui.value_text, buffer);
}

int click_on_button_sensitivity(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(
        game->game_variable.window);
    button_t *buttons[] = {&game->ui.sensitivity_ui.plus,
        &game->ui.sensitivity_ui.minus, &game->ui.sensitivity_ui.back, NULL};
    sfFloatRect button_bounds;

    for (int i = 0; buttons[i]; i++) {
        button_bounds = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
        if (sfFloatRect_contains(&button_bounds,
            (sfVector2f){mouse_pos.x, mouse_pos.y})) {
            update_sensitivity_value(game, i);
            sfMusic_play(game->sound_effects.click);
            return 1;
        }
    }
    return 0;
}

void update_volume_values(game_t *game)
{
    char buffer[8];

    snprintf(buffer, sizeof(buffer), "%d", (int)game->settings.music_volume);
    sfText_setString(game->ui.volume_ui.value_text, buffer);
    snprintf(buffer, sizeof(buffer), "%d", (int)game->settings.sfx_volume);
    sfText_setString(game->ui.volume_ui.sfx_value_text, buffer);
}

static void update_volume(game_t *game, int i)
{
    if (i == 0 && game->settings.music_volume < 100)
        game->settings.music_volume += 5;
    if (i == 1 && game->settings.music_volume > 0)
        game->settings.music_volume -= 5;
    if (i == 2 && game->settings.sfx_volume < 100)
        game->settings.sfx_volume += 5;
    if (i == 3 && game->settings.sfx_volume > 0)
        game->settings.sfx_volume -= 5;
    if (i == 4) {
        game->ui.settings_ui.selected_option = SETTINGS_IN;
        return;
    }
    update_volume_values(game);
}

int click_on_button_volume(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(
        game->game_variable.window);
    button_t *buttons[] = {&game->ui.volume_ui.plus, &game->ui.volume_ui.minus,
        &game->ui.volume_ui.sfx_plus, &game->ui.volume_ui.sfx_minus,
        &game->ui.volume_ui.back, NULL};
    sfFloatRect button_bounds;
    int i;

    for (i = 0; buttons[i]; i++) {
        button_bounds = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
        if (sfFloatRect_contains(&button_bounds,
            (sfVector2f){mouse_pos.x, mouse_pos.y})) {
            update_volume(game, i);
            sfMusic_play(game->sound_effects.click);
            return 1;
        }
    }
    return 0;
}
