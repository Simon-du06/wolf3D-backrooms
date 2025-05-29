/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

static void add_event_to_end(event_t **head, event_t *new_event)
{
    event_t *temp = *head;

    if (*head == NULL) {
        *head = new_event;
        return;
    }
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = new_event;
}

void create_and_add_event(game_t *game,
    void *data, float delay, event_type_t type)
{
    event_t *new_event = malloc(sizeof(event_t));

    new_event->data = data;
    new_event->delay = delay;
    new_event->type = type;
    new_event->next = NULL;
    if (game->events_manager == NULL) {
        game->events_manager = new_event;
    } else {
        add_event_to_end(&game->events_manager, new_event);
    }
}

static void new_transition(game_t *game, int delay)
{
    game->transition.is_in_transition = true;
    game->transition.delay = (float)(delay);
    game->transition.mid_delay = (float)(delay) / 2.0f;
    game->transition.color = sfBlack;
}

void screen_shake_event(game_t *game, int params)
{
    game->screen_shake.is_active = true;
    game->screen_shake.duration = params;
    game->screen_shake.time_left = params;
    return;
}

static void delete_block(game_t *game, int *data)
{
    sfVector2u pos = {data[0], data[1]};
    int which_block = data[2];
    game_state_t which_room = data[3];

    if (data[0] < 0 || data[0] >= ROOM_SIZE ||
        data[1] < 0 || data[1] >= ROOM_SIZE) {
        printf("Invalid block coordinates: %d, %d\n", data[0], data[1]);
        free(data);
        return;
    }
    if (which_room == LEVEL_1 || which_room == POOL_ROOMS)
        game->room_manager->elevator[pos.x][pos.y] = which_block;
    if (data)
        free(data);
}

void respawn_player(game_t *game)
{
    game->game_variable.health = 100;
    switch (game->level) {
        case LEVEL_1:
            game->player->x = SPAWN_X;
            game->player->y = SPAWN_Y;
            break;
        case POOL_ROOMS:
            game->player->x = SPAWN_X;
            game->player->y = SPAWN_Y;
            break;
        default:
            break;
    }
    create_screen_msg(game, "You have been revived at the elevator", 4.0f);
}

static void new_switch(game_t *game)
{
    switch (game->events_manager->type) {
    case EVENT_PLAY_SOUND:
        sfMusic_play((sfMusic *)game->events_manager->data);
        break;
    case EVENT_SCREEN_SHAKE:
        screen_shake_event(game, (int)game->events_manager->data);
        break;
    case EVENT_SUPPR_BLOCK:
        delete_block(game, (int *)game->events_manager->data);
        break;
    case EVENT_DEL_ENEMY:
        delete_enemy(game, (sfVector2f *)game->events_manager->data);
        break;
    case EVENT_ADD_ITEM:
        add_item_to_inv(game, (which_item_t)game->events_manager->data);
        break;
    default:
    }
}

static void do_event(game_t *game)
{
    switch (game->events_manager->type) {
    case EVENT_CHANGE_LEVEL:
        change_level(game);
        break;
    case EVENT_MESSAGE:
        create_screen_msg(game, (char *)game->events_manager->data, 5.0f);
        break;
    case EVENT_TRANSITION:
        new_transition(game, (int)game->events_manager->data);
        break;
    case EVENT_RESPAWN_PLAYER:
        respawn_player(game);
        break;
    default:
        new_switch(game);
    }
}

static void delete_event(game_t *game, event_t *current,
    event_t *next, event_t *prev)
{
    if (current->delay <= 0.0f) {
        do_event(game);
        if (prev == NULL) {
            game->events_manager = next;
        } else {
            prev->next = next;
        }
        free(current);
    } else {
        current->delay -= 0.1;
        prev = current;
    }
}

void check_event_list(game_t *game)
{
    event_t *current = game->events_manager;
    event_t *prev = NULL;
    event_t *next;

    update_scenario(game);
    while (current) {
        next = current->next;
        delete_event(game, current, next, prev);
        current = next;
    }
}
