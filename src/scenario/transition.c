/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

static int get_alpha(game_t *game, int which)
{
    if (which == 1) {
        game->transition.alpha -= 3;
        if (game->transition.alpha <= 0)
            game->transition.alpha = 0;
        return game->transition.alpha;
    } else {
        game->transition.alpha += 3;
        if (game->transition.alpha >= 255)
            game->transition.alpha = 255;
        return game->transition.alpha;
    }
}

static void destroy_transition(game_t *game)
{
    game->transition.is_in_transition = false;
    sfRectangleShape_destroy(game->transition.rect);
}

void render_transition(game_t *game)
{
    float delay = game->transition.delay;

    if (game->transition.is_in_transition == false)
        return;
    if (delay <= 0.0f) {
        game->transition.is_in_transition = false;
        return;
    }
    if (is_clock_good(&game->game_variable.trans_clock, 0.02)) {
        if (delay >= game->transition.mid_delay) {
            sfRectangleShape_setFillColor(game->transition.rect,
                sfColor_fromRGBA(0, 0, 0, get_alpha(game, 0)));
        }
        if (delay <= game->transition.mid_delay) {
            sfRectangleShape_setFillColor(game->transition.rect,
            sfColor_fromRGBA(0, 0, 0, get_alpha(game, 1)));
        }
        game->transition.delay -= 0.02f;
    }
    sfRenderWindow_drawRectangleShape(game->game_variable.window,
        game->transition.rect, NULL);
}
