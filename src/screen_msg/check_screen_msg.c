/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if screen messages should be removed based on their timer
*/

#include "game.h"

static void free_single_screen_msg(screen_msg_t *msg, screen_msg_t **prev,
    screen_msg_t *next, game_t *game)
{
    if (*prev == NULL) {
        game->all_msg = next;
    } else {
        (*prev)->next = next;
    }
    if (!msg)
        return;
    if (msg->text)
        sfText_destroy(msg->text);
    free(msg);
}

void check_screen_msg(game_t *game)
{
    screen_msg_t *current = game->all_msg;
    screen_msg_t *prev = NULL;
    screen_msg_t *next;
    bool message_removed = false;

    if (!current)
        return;
    while (current) {
        next = current->next;
        current->time_appear -= 0.1f;
        if (current->time_appear <= 0.0f) {
            free_single_screen_msg(current, &prev, next, game);
            message_removed = true;
        } else {
            prev = current;
        }
        current = next;
    }
    if (message_removed && game->all_msg != NULL)
        update_all_screen_msg_positions(game);
}
