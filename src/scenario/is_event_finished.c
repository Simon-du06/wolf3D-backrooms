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

    shake_params[0] = 40.0f;
    shake_params[1] = 1.2f;
    create_and_add_event(game, shake_params, 7.2f, EVENT_SCREEN_SHAKE);
}

int is_event_1_is_finished(void *t)
{
    game_t *game = (game_t *)(t);

    if (game->player->x > 122 && game->player->x < 149 && game->player->y > 218
        && game->player->y < 245) {
            sfMusic_stop(game->sound_effects.hotel_room);
            create_and_add_event(game, "The elevator is closing", 0, EVENT_MESSAGE);
            game->room_manager->spawn[7][11] = 5;
            create_and_add_event(game, (void *)game->sound_effects.elevator, 0.0f, EVENT_PLAY_SOUND);
            add_event_shake(game);
            create_and_add_event(game, "You feel strange,this elevator \ntakes so long...", 5.0f, EVENT_MESSAGE);
            create_and_add_event(game, (void *)6, 16.0f, EVENT_TRANSITION);
            create_and_add_event(game, (void *)LEVEL_1, 19.0f, EVENT_CHANGE_LEVEL);
            create_and_add_event(game, "New objctif : Inspect the elevator", 19.0f, EVENT_MESSAGE);
            game->narrative.objectif = "Inspect the elevator...";
            sfText_setString(game->ui.pause_menu_ui.objective_ui.chapter_text, "The Backrooms.");
            sfText_setString(game->ui.pause_menu_ui.objective_ui.objective_text, "Inspect the elevator...");
            game->narrative.chapter = 1;
            return 1;
        }
    return 0;
}

int is_event_2_is_finished(void *t)
{
    int *value = get_if_inspected();
    game_t *game = (game_t *)(t);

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
