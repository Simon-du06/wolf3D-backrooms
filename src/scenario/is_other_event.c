/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

int *get_if_inspected(void)
{
    static int value;

    return &value;
}

int is_event_6_is_finished(void *t)
{
    game_t *game = (game_t *)t;

    if (game->game_variable.score >= 10) {
        game->room_manager->elevator[7][11] = 0;
        create_and_add_event(game, (void *)"Escape the Backrooms",
        0.0f, EVENT_MESSAGE);
        game->narrative.chapter = 6;
        return 1;
    }
    return 0;
}

static void create_all_event(game_t *game, int *block_data)
{
    create_and_add_event(game, (void *)game->sound_effects.elevator, 0.0f,
    EVENT_PLAY_SOUND);
    create_and_add_event(game,
    "It feels strange,this elevator \ntakes so long...", 5.0f, EVENT_MESSAGE);
    create_and_add_event(game, (void *)8, 10.0f, EVENT_SCREEN_SHAKE);
    create_and_add_event(game, (void *)6, 16.0f, EVENT_TRANSITION);
    create_and_add_event(game, (void *)REAL_WORLD, 19.0f, EVENT_CHANGE_LEVEL);
    create_and_add_event(game, "Congrats, you finish the game.", 23.0f,
        EVENT_MESSAGE);
    create_and_add_event(game, (void *)(block_data), 19.0f, EVENT_SUPPR_BLOCK);
}

int is_event_7_is_finished(void *t)
{
    game_t *game = (game_t *)t;
    int *block_data = create_block_data(7, 11, 0, REAL_WORLD);

    if (game->player->x > 16217 && game->player->x < 16251
    && game->player->y > 16118 && game->player->y < 16156) {
        game->narrative.chapter = 7;
        game->room_manager->elevator[7][11] = 5;
        sfMusic_stop(game->sound_effects.pool_room);
        create_all_event(game, block_data);
        return 1;
    }
    free(block_data);
    return 0;
}
