/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

static void add_event_shake(game_t *game)
{
    float *shake_params = malloc(sizeof(float) * 2);

    if (!shake_params)
        return;
    shake_params[0] = 40.0f;
    shake_params[1] = 1.2f;
    create_and_add_event(game, shake_params, 7.2f, EVENT_SCREEN_SHAKE);
}

static void create_event_1(game_t *game)
{
    create_and_add_event(game, (void *)game->sound_effects.elevator,
    0.0f, EVENT_PLAY_SOUND);
    // add_event_shake(game);
    create_and_add_event(game,
    "You feel strange,this elevator \ntakes so long...", 5.0f, EVENT_MESSAGE);
    create_and_add_event(game, (void *)6, 16.0f, EVENT_TRANSITION);
    create_and_add_event(game, (void *)LEVEL_1, 19.0f, EVENT_CHANGE_LEVEL);
    create_and_add_event(game, "New objctif : Inspect the elevator", 19.0f,
    EVENT_MESSAGE);
    game->narrative.objectif = "Inspect the elevator...";
    sfText_setString(game->ui.pause_menu_ui.objective_ui.chapter_text,
        "The Backrooms.");
    sfText_setString(game->ui.pause_menu_ui.objective_ui.objective_text,
        "Inspect the elevator...");
    game->narrative.chapter = 1;
}

int is_event_1_is_finished(void *t)
{
    game_t *game = (game_t *)(t);

    if (game->player->x > 122 && game->player->x < 149 && game->player->y > 218
        && game->player->y < 245) {
            sfMusic_stop(game->sound_effects.hotel_room);
            create_and_add_event(game, "The elevator is closing",
                0, EVENT_MESSAGE);
            game->room_manager->spawn[7][11] = 5;
            create_event_1(game);
            return 1;
        }
    return 0;
}

int is_event_2_is_finished(void *t)
{
    game_t *game = (game_t *)(t);

    if (game->narrative.chapter == 2)
        return 1;
    return 0;
}

int is_event_3_is_finished(void *t)
{
    game_t *game = (game_t *)t;

    if (game->narrative.chapter == 3)
        return 1;
    return 0;
}

int is_event_4_is_finished(void *t)
{
    game_t *game = (game_t *)t;

    if (game->narrative.chapter == 4)
        return 1;
    return 0;
}

static void add_all_event(game_t *game)
{
    int *block_data = create_block_data(7, 11, 0, POOL_ROOMS);

    create_and_add_event(game, "The elevator is closing", 0, EVENT_MESSAGE);
    create_and_add_event(game, (void *)game->sound_effects.elevator, 0.0f,
    EVENT_PLAY_SOUND);
    game->room_manager->elevator[7][11] = 5;
    create_and_add_event(game,
    "You feel strange,this elevator \ntakes so long...", 5.0f, EVENT_MESSAGE);
    create_and_add_event(game, (void *)6, 16.0f, EVENT_TRANSITION);
    create_and_add_event(game, (void *)POOL_ROOMS, 19.0f, EVENT_CHANGE_LEVEL);
    create_and_add_event(game, (void *)(block_data), 19.0f, EVENT_SUPPR_BLOCK);
    game->narrative.objectif = "Kill 20 thung thung";
    create_and_add_event(game, "New objctif : Kill 20 Thung thung", 19.0f,
        EVENT_MESSAGE);
}

int is_event_5_is_finished(void *t)
{
    game_t *game = (game_t *)t;

    if (game->player->x > 16217 && game->player->x < 16251
    && game->player->y > 16118 && game->player->y < 16156) {
        game->narrative.chapter = 5;
        sfMusic_stop(game->sound_effects.main_music);
        sfMusic_stop(game->sound_effects.buzzing);
        add_all_event(game);
        sfText_setString(game->ui.pause_menu_ui.objective_ui.chapter_text,
            "The Pool Rooms.");
        sfText_setString(game->ui.pause_menu_ui.objective_ui.objective_text,
            "Kill 20 thung thung");
        add_item_at(game, GUN, 2);
        return 1;
    }
    return 0;
}
