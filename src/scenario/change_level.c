/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

static void change_level_one(game_t *game)
{
    game->level = LEVEL_1;
    game->player->x = SPAWN_X;
    game->player->y = SPAWN_Y;
    create_enemy(BACTERIA, game, 0, (sfVector2f) {15271, 15465});
    create_enemy(BACTERIA, game, 0, (sfVector2f) {15488, 16014});
    sfMusic_play(game->sound_effects.main_music);
    sfMusic_play(game->sound_effects.buzzing);
    sfMusic_setLooping(game->sound_effects.main_music, true);
    sfMusic_setLooping(game->sound_effects.buzzing, true);
}

static void change_real_world(game_t *game)
{
    game->level = REAL_WORLD;
    game->info_level.is_player_is_in_sp_room = HOTEL;
    if (game->player->x > 300)
        game->player->x = 100;
    if (game->player->y > 300)
        game->player->y = 100;
    game->narrative.chapter = 0;
    sfMusic_play(game->sound_effects.hotel_room);
    sfMusic_setLooping(game->sound_effects.hotel_room, true);
}

void create_all_thung(game_t *game)
{
    create_enemy(TUNG_SAHUR, game, 0, VECT {15956, 16040});
    create_enemy(TUNG_SAHUR, game, 0, VECT {15960, 16090.941406});
    create_enemy(TUNG_SAHUR, game, 0, VECT {15909.580078, 15996.214844});
    create_enemy(TUNG_SAHUR, game, 0, VECT {15709.221680, 15996.578125});
    create_enemy(TUNG_SAHUR, game, 0, VECT {15486.527344, 15912.317383});
    create_enemy(TUNG_SAHUR, game, 0, VECT {15365.431641, 15974.558594});
    create_enemy(TUNG_SAHUR, game, 0, VECT {15463.427734, 16054.176758});
    create_enemy(TUNG_SAHUR, game, 0, VECT {15471.820312, 16091.356445});
}

static void change_pool_room(game_t *game)
{
    game->level = POOL_ROOMS;
    delete_all_enemy_by(game, BACTERIA);
    create_all_thung(game);
    sfMusic_play(game->sound_effects.pool_room);
    sfMusic_setLooping(game->sound_effects.pool_room, true);
}

void change_level(game_t *game)
{
    switch ((game_state_t)game->events_manager->data) {
    case LEVEL_1:
        change_level_one(game);
        break;
    case REAL_WORLD:
        change_real_world(game);
        break;
    case POOL_ROOMS:
        change_pool_room(game);
    default:
        break;
    }
}
