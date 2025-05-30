/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Functions for player movement and controls
*/

#include "game.h"

void try_move_player(game_t *game, player_t *player, float new_x, float new_y)
{
    if (!is_wall(game->room_manager, new_x, player->y, game))
        player->x = new_x;
    if (!is_wall(game->room_manager, player->x, new_y, game))
        player->y = new_y;
}

static float get_forward_position_x(player_t *player, int move_speed)
{
    return player->x + move_speed * cos(player->angle);
}

static float get_forward_position_y(player_t *player, int move_speed)
{
    return player->y + move_speed * sin(player->angle);
}

static float get_backward_position_x(player_t *player, int move_speed)
{
    return player->x - move_speed * cos(player->angle);
}

static float get_backward_position_y(player_t *player, int move_speed)
{
    return player->y - move_speed * sin(player->angle);
}

static float calculate_head_bobbing(game_t *game)
{
    float elapsed = sfTime_asSeconds(
        sfClock_getElapsedTime(game->game_variable.timer_clock));
    float bob_offset = 0.0f;

    if (!game->head.is_moving) {
        game->head.head_bob_time *= 0.9f;
        if (fabs(game->head.head_bob_time) < 0.01f)
            game->head.head_bob_time = 0.0f;
        return 0.0f;
    }
    game->head.head_bob_time += elapsed * 8.0f;
    bob_offset = sin(game->head.head_bob_time) * game->head.bob_intensity;
    game->head.offset = bob_offset;
}

static void handle_forward_movement(game_t *game, player_t *player,
    int move_speed)
{
    float tmp_x = get_forward_position_x(player, move_speed);
    float tmp_y = get_forward_position_y(player, move_speed);

    if (game->is_running) {
        game->head.is_moving = true;
        calculate_head_bobbing(game);
        tmp_x = get_forward_position_x(player, move_speed);
        tmp_y = get_forward_position_y(player, move_speed);
        game->is_running = false;
    }
    if (!is_wall(game->room_manager, tmp_x, tmp_y, game) || GOD_MODE) {
        player->x = tmp_x;
        player->y = tmp_y;
    }
    try_move_player(game, player, tmp_x, tmp_y);
}

static void handle_backward_movement(game_t *game,
    player_t *player, int move_speed)
{
    float tmp_x = get_backward_position_x(player, move_speed);
    float tmp_y = get_backward_position_y(player, move_speed);

    if (!is_wall(game->room_manager, tmp_x, tmp_y, game) || GOD_MODE) {
        player->x = tmp_x;
        player->y = tmp_y;
    }
    try_move_player(game, player, tmp_x, tmp_y);
}

static void handle_rotation(player_t *player, float rotation_speed)
{
    if (sfKeyboard_isKeyPressed(sfKeyQ) ||
        sfKeyboard_isKeyPressed(sfKeyLeft))
        player->angle -= rotation_speed;
    else if (sfKeyboard_isKeyPressed(sfKeyD) ||
        sfKeyboard_isKeyPressed(sfKeyRight))
        player->angle += rotation_speed;
}

void update_player(game_t *game, player_t *player)
{
    int move_speed = 2;
    float rotation_speed = 0.03 * game->settings.mouse_sensitivity;

    game->head.is_moving = false;
    if (!is_clock_good(&game->game_variable.mouvement, 0.01))
        return;
    if (game->is_in_pause == true)
        return;
    if (sfKeyboard_isKeyPressed(sfKeyZ) ||
        sfKeyboard_isKeyPressed(sfKeyUp)) {
        handle_forward_movement(game, player, move_speed);
    }
    if (sfKeyboard_isKeyPressed(sfKeyS) ||
        sfKeyboard_isKeyPressed(sfKeyDown)) {
        handle_backward_movement(game, player, move_speed);
    }
    if (sfKeyboard_isKeyPressed(sfKeyLShift))
        game->is_running = true;
    handle_rotation(player, rotation_speed);
}
