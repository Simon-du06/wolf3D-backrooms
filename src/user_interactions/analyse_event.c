/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

void check_click(game_t *game, sfEvent *event)
{
    if (click_on_button(game, event))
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
        is_clock_good(&game->game_variable.click_clock, 0.1)) {
        check_click(game, event);
    }
}

// void are_buttons_value_pressed(game_info_t *game, sfVector2i *new)
// {
//     button_t *buttons[] = {&game->ui.minus_power, &game->ui.minus_range,
//     &game->ui.plus_power, &game->ui.plus_range, NULL};
//     void (*ptr[])(game_info_t *) = {minus_power, minus_range, add_power,
//         add_range};
//     sfFloatRect button;

//     for (int i = 0; buttons[i]; i++) {
//         button = sfRectangleShape_getGlobalBounds(buttons[i]->rect);
//         if (sfFloatRect_contains(&button, new->x, new->y)) {
//             buttons[i]->color = PRESSED_C;
//             sfRectangleShape_setFillColor(buttons[i]->rect, buttons[i]->color);
//             (*ptr[i])(game);
//             sfMusic_play(game->ui.sound_effct);
//             reset_button_color(buttons, i);
//             update_button_values(game);
//         }
//     }
// }
