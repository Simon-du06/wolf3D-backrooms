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

static void change_level_one(game_t *game)
{
    game->level = LEVEL_1;
    game->player->x = 16179;
    game->player->y = 16132;
    sfMusic_play(game->sound_effects.main_music);
    sfMusic_setLoop(game->sound_effects.main_music, sfTrue);
}

static void change_real_world(game_t *game)
{
    game->level = REAL_WORLD;
    sfMusic_play(game->sound_effects.hotel_room);
    sfMusic_setLoop(game->sound_effects.hotel_room, sfTrue);
}

static void change_level(game_t *game)
{
    switch ((game_state_t)game->events_manager->data) {
    case LEVEL_1:
        change_level_one(game);
        break;
    case REAL_WORLD:
        change_real_world(game);
        break;
    default:
        break;
    }
}

static void new_transition(game_t *game, int delay)
{
    game->transition.is_in_transition = true;
    game->transition.delay = (float)(delay);
    game->transition.mid_delay = (float)(delay) / 2.0f;
    game->transition.color = sfBlack;
}

void screen_shake_event(game_t *game, float *params)
{
    return;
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
    case EVENT_PLAY_SOUND:
        sfMusic_play((sfMusic *)game->events_manager->data);
        break;
    case EVENT_SCREEN_SHAKE: 
        screen_shake_event(game, (float *)game->events_manager->data);
        break;
    default:
        break;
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
        current = next;
    }
}