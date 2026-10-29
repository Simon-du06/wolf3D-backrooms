/*
** EPITECH PROJECT, 2025
** check_event_button
** File description:
** check if the button is pressed and does the function associated
*/

#include "game.h"

static void initialisation(game_t *game, game_state_t new_state)
{
    if (game->narrative.chapter >= 5) {
        new_state = POOL_ROOMS;
        create_and_add_event(game,
        (void *)new_state, 3.0f, EVENT_CHANGE_LEVEL);
    }
}

static void start_game(game_t *game)
{
    game_state_t new_state = REAL_WORLD;

    create_and_add_event(game, (void *)4, 0.0f, EVENT_TRANSITION);
    if (game->narrative.chapter == 0) {
        add_item_at(game, KNIFE, 0);
        create_and_add_event(game, (void *)new_state, 3.0f,
        EVENT_CHANGE_LEVEL);
        create_and_add_event(game, "Ahh, I should go home now", 6.0f,
            EVENT_MESSAGE);
        create_and_add_event(game, "New objetif : Go to the elevator",
            8.0f, EVENT_MESSAGE);
        game->info_level.is_player_is_in_sp_room = HOTEL;
    } else if (game->narrative.chapter < 5) {
        new_state = LEVEL_1;
        create_and_add_event(game, (void *)new_state,
        3.0f, EVENT_CHANGE_LEVEL);
    }
    initialisation(game, new_state);
}

static void open_settings(game_t *game)
{
    game->ui.main_menu.selected_option = MAIN_OPTION_SETTINGS;
}

void quit_game(game_t *game)
{
    sfRenderWindow_close(game->game_variable.window);
}

int main_menu_button(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(
        game->game_variable.window);
    button_t *buttons[] = {&game->ui.main_menu.play,
        &game->ui.main_menu.settings, &game->ui.main_menu.quit, NULL};
    void (*ptr[])(game_t *) = {start_game, open_settings, quit_game};
    sfFloatRect button_bounds;

    for (int i = 0; buttons[i]; i++) {
        button_bounds = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
        if (sfFloatRect_contains(&button_bounds,
            (sfVector2f){mouse_pos.x, mouse_pos.y})) {
            sfMusic_play(game->sound_effects.click);
            ptr[i](game);
            return 1;
        }
    }
    return 0;
}

int which_settings_menu(game_t *game)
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
            && which_settings_menu(game)) {
            return 1;
        }
    } else {
        check_click_pause(game);
    }
    return 0;
}
