/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap we'll split it later
*/

#include "game.h"

void update_run_level(game_t *game)
{
    return;
}

void update_pool_rooms(game_t *game)
{
    return;
}

void update_level_1(game_t *game)
{
    int value = game->narrative.quest->is_event_finished((void *)game);

    if (value) {
        game->narrative.quest = game->narrative.quest->next;
    }
}

void update_elevator_start(game_t *game)
{
    return;
}

void update_real_world(game_t *game)
{
    int value = game->narrative.quest->is_event_finished((void *)game);

    if (value) {
        game->narrative.quest = game->narrative.quest->next;
    }
}

void update_scenario(game_t *game)
{
    switch (game->level) {
        case REAL_WORLD:
            update_real_world(game);
            break;
        case LEVEL_1:
            update_level_1(game);
            break;
        case POOL_ROOMS:
            update_pool_rooms(game);
            break;
        case RUN_LEVEL:
            update_run_level(game);
            break;
        default:
            break;
    }
}
