/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

void start_pause_menu(game_t *game)
{
    if (game->is_in_pause == true) {
        stop_or_resume_clock(game, 1);
        game->is_in_pause = false;
        return;
    }
    game->is_in_pause = true;
    stop_or_resume_clock(game, 0);
}

void check_click(game_t *game, sfEvent *event)
{
    if (click_on_button(game))
        return;
    // if (game->ui.inventory_ui.selected_id == 2)
    game->is_attacking = true;
    // if (game->level > 0 && !game->is_in_pause) {
    //     create_enemy(ENTITY_BULLET, game, 0.0f, VECT {game->player->x, game->player->y});
    //     sfMusic_play(game->sound_effects.gunshot);
    // }
}

static void check_input(game_t *game, sfEvent *event)
{
    if (sfKeyboard_isKeyPressed(sfKeyEscape)
        && is_clock_good(&game->game_variable.escape_clock, 0.5)) {
        start_pause_menu(game);
    }
    if (sfMouse_isButtonPressed(sfMouseLeft) &&
        is_clock_good(&game->game_variable.click_clock, 0.3))
        check_click(game, event);
    if (game->is_in_pause == false &&
    is_clock_good(&game->game_variable.event_clock, 0.1))
        check_event_list(game);
    if (game->all_msg != NULL &&
    is_clock_good(&game->game_variable.screen_clock, 0.1))
        check_screen_msg(game);
    if (sfKeyboard_isKeyPressed(sfKeyR) &&
    is_clock_good(&game->game_variable.escape_clock, 0.5f))
        game->ui.inventory_ui.is_visible = !(game->ui.inventory_ui.is_visible);
}

void analyse_events(sfRenderWindow *window, sfEvent *event, game_t *game)
{
    while (sfRenderWindow_pollEvent(window, event)) {
        if (event->type == sfEvtClosed)
            sfRenderWindow_close(window);
    }
    if (is_clock_good(&game->game_variable.timer_clock, 1.0))
        update_timer(game);
    check_input(game, event);
    if (event->type == sfEvtKeyPressed) {
        if (event->key.code == sfKeyF) {
            game->settings.flashlight_on = !game->settings.flashlight_on;
        }
    }
    check_in_sp_room(game);
    update_sound(game);
}
