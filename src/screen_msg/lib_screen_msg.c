/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

static float calculate_text_size(sfVector2u window_size)
{
    return (float)window_size.y * 0.04f;
}

static void update_pos(screen_msg_t *current,
    sfVector2u window_size, int index, int spacing)
{
    float y_start = window_size.y * 0.05f;
    float y_pos = y_start + index * spacing;
    sfFloatRect text_bounds = sfText_getLocalBounds(current->text);
    float x_pos = (window_size.x - text_bounds.width) / 2.0f
        - text_bounds.left;

    sfText_setPosition(current->text, (sfVector2f){x_pos, y_pos});
}

void update_all_screen_msg_positions(game_t *game)
{
    screen_msg_t *current = game->all_msg;
    sfVector2u window_size = game->game_variable.size_window;
    float text_size = calculate_text_size(window_size);
    float spacing = text_size * 1.2f;
    int index = 0;
    
    while (current) {
        update_pos(current, window_size, index, spacing);
        current = current->next;
        index++;
    }
}

static void add_to_end(screen_msg_t **head,
    screen_msg_t *new_event, game_t *game)
{
    screen_msg_t *temp = *head;

    if (*head == NULL) {
        *head = new_event;
        new_event->next = NULL;
        update_all_screen_msg_positions(game);
        return;
    }
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = new_event;
    new_event->next = NULL;
    update_all_screen_msg_positions(game);
}

static int addtime(screen_msg_t *tmp, float time)
{
    tmp->time_appear += time;
    if (tmp->time_appear > time)
        tmp->time_appear = time;
    return 1;
}

static int check_screen_msg_exist(game_t *game,
    char const *text, float time_appear)
{
    screen_msg_t *tmp = game->all_msg;

    if (game->all_msg == NULL)
        return 0;
    while (tmp) {
        if (strcmp(text, sfText_getString(tmp->text)) == 0) {
            return addtime(tmp, time_appear);
        }
        tmp = tmp->next;
    }
    return 0;
}

void create_screen_msg(game_t *game, char const *text, float time_appear)
{
    screen_msg_t *new;

    if (game->all_msg != NULL &&
        check_screen_msg_exist(game, text, time_appear))
        return;
    new = malloc(sizeof(screen_msg_t));
    new->text = sfText_create();
    sfText_setFont(new->text, game->ui.font);
    sfText_setString(new->text, text);
    new->time_appear = time_appear;
    new->next = NULL;
    add_to_end(&game->all_msg, new, game);
}

void render_screen_msg(game_t *game)
{
    screen_msg_t *current = game->all_msg;

    if (!current)
        return;
    while (current) {
        sfRenderWindow_drawText(game->game_variable.window,
            current->text, NULL);
        current = current->next;
    }
}
