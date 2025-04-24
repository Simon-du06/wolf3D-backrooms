/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

int is_event_1_is_finished(game_t *game)
{
    if (game->player->x > 200 && game->player->x < 210 && game->player->y > 200
        && game->player->y < 210) {
            create_and_add_event(game, "The elevator is closing", 0, EVENT_MESSAGE);
            create_and_add_event(game, (void *)game->sound_effects.elevator, 0.0f, EVENT_PLAY_SOUND);
            create_and_add_event(game, (void *)4, 3.0f, EVENT_TRANSITION);
            create_and_add_event(game, "You feel strange, this elevator takes so long...", 7, EVENT_MESSAGE);
            create_and_add_event(game, "New objctif : Inspect the elevator", 15.0f, EVENT_MESSAGE);
            game->narrative.objectif = "Inspect the elevator...";
            return 1;
        }
    return 0;
}

int is_event_2_is_finished(game_t *game)
{
    int *value = get_if_inspected();

    if (*value == 1) {
        game->narrative.current_chapter = "The Backrooms.";
        game->narrative.objectif = "Find the notice of the elevator";
        create_and_add_event(game, "New objectif : Find the notice", 0.0f, EVENT_MESSAGE);
        return 1;
    }
    return 0;
}

int is_event_3_is_finished(void *t)
{
    game_t *game = (game_t *)t;

    return 0;
}

int is_event_4_is_finished(void *t)
{
    game_t *game = (game_t *)t;

    return 0;
}

int is_event_5_is_finished(void *t)
{
    game_t *game = (game_t *)t;

    return 0;
}
