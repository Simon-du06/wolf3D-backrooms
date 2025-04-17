/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

void check_click(game_t *game, sfEvent *event)
{
    if (click_on_button(game))
        return;
}

void analyse_events(sfRenderWindow *window, sfEvent *event, game_t *game)
{
    while (sfRenderWindow_pollEvent(window, event)) {
        if (event->type == sfEvtClosed)
            sfRenderWindow_close(window);
    }
    if (sfKeyboard_isKeyPressed(sfKeyEscape))
        sfRenderWindow_close(window);
    if (sfMouse_isButtonPressed(sfMouseLeft) &&
        is_clock_good(&game->game_variable.click_clock, 0.2)) {
        check_click(game, event);
    }
    if (is_clock_good(&game->game_variable.event_clock, 0.1)) {
        check_event_list(game);
    }
}
