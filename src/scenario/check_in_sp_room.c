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

void check_in_sp_room(game_t *game)
{
    switch (game->level)
    {
    case REAL_WORLD:
        check_sp_place_r(game);
        break;
    default:
        break;
    }
}
