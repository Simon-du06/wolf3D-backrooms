/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

static void del_block(sfVector2f map_pos, game_t *game)
{
    int xi = (int)map_pos.x;
    int yi = (int)map_pos.y;

    if (xi < 0 || xi >= ROOM_SIZE || yi < 0 || yi >= ROOM_SIZE)
        return;
    game->room_manager->spawn[xi - 1][yi - 1] = 0;
}

static void check_sp_place_r(game_t *game)
{
    if (game->info_level.what_block_looking.material == 5
        && game->narrative.chapter == 0) {
        create_screen_msg(game, "Press E to open elevator", 0.5f);
        if (sfKeyboard_isKeyPressed(sfKeyE)) {
            del_block(game->info_level.what_block_looking.pos, game);
        }
    }
}

static void check_sp_place_b(game_t *game)
{
    if (game->info_level.what_block_looking.material == 5
        && game->narrative.chapter == 1) {
        create_screen_msg(game, "Press E to inspect the elevator", 0.5f);
        if (sfKeyboard_isKeyPressed(sfKeyE)) {
            create_screen_msg(game, "You need to find the elevator notice", 5.0f);
            create_and_add_event(game, "New objectif : Find the notice", 5.0f, EVENT_MESSAGE);
            sfText_setString(game->ui.pause_menu_ui.objective_ui.objective_text, "Find the notice");
            game->narrative.chapter = 2;
        }
    }
    if (game->info_level.what_block_looking.material == 2
        && game->narrative.chapter == 2) {
        create_screen_msg(game, "Press E to take a book", 0.5f);
        if (sfKeyboard_isKeyPressed(sfKeyE)) {
            add_item_to_inv(game, BOOK);
            create_screen_msg(game, "You find the elevator notice !", 1.0f);
            create_and_add_event(game, "New objectif : Get back to the elevator", 4.0f, EVENT_MESSAGE);
            sfText_setString(game->ui.pause_menu_ui.objective_ui.objective_text, "Get back to the elevator");
            game->narrative.chapter = 3;
        }
    }
    if (game->info_level.what_block_looking.material == 5
        && game->narrative.chapter == 3) {
        create_screen_msg(game, "Press E to use the elevator notice", 0.5f);
        if (sfKeyboard_isKeyPressed(sfKeyE)) {
            create_screen_msg(game, "You opened the elevator but...", 3.0f);
            create_screen_msg(game, "You need an engrenage", 3.0f);
            create_and_add_event(game, (void *)"New objectif : Find the engrenage", 5.0f, EVENT_MESSAGE);
            sfText_setString(game->ui.pause_menu_ui.objective_ui.objective_text, "Find the engrenage");
            game->narrative.chapter = 4;
        }
    }
}

void check_in_sp_room(game_t *game)
{
    switch (game->level)
    {
    case REAL_WORLD:
        check_sp_place_r(game);
        break;
    case LEVEL_1:
        check_sp_place_b(game);
    default:
        break;
    }
}
