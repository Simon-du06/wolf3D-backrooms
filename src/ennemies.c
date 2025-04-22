/*
** EPITECH PROJECT, 2025
** ennemies
** File description:
** contain what is needed to animate ennemies and display them
*/

#include "game.h"

static void move_rect(sfIntRect *rect, int offset, int max_value)
{
    rect->left += offset;
    if (max_value <= rect->left)
        rect->left = 0;
}

void update_game(sfClock *clock, sfIntRect *rect, sfRenderWindow *window)
{
    sfTime time;
    float seconds;

    time = sfClock_getElapsedTime(clock);
    seconds = time.microseconds / 100000.0;
    if (seconds > 1.0) {
        move_rect(rect, 32, 192);
        sfClock_restart(clock);
    }
}

void add_linkedlist(game_t *game, enemy_t *entity)
{
    entity->next = game->map->enemies;
    game->map->enemies = entity;
}

void create_bacteria(game_t *game, float delay, sfVector2f pos)
{
    enemy_t *bacteria = malloc(sizeof(enemy_t));

    if (bacteria == NULL)
        return;
    bacteria->texture = sfTexture_createFromFile("assets/sprites/ducky.png", NULL);
    bacteria->rect = (sfIntRect) {0, 32, 32, 32};
    bacteria->scale = (sfVector2f) {7, 7};
    bacteria->sprite = sfSprite_create();
    sfSprite_setScale(bacteria->sprite, bacteria->scale);
    sfSprite_setTexture(bacteria->sprite, bacteria->texture, sfTrue);
    sfSprite_setTextureRect(bacteria->sprite, bacteria->rect);
    add_linkedlist(game, bacteria);
}

void create_tung_sahur(game_t *game, float delay, sfVector2f pos)
{
    enemy_t *bacteria = malloc(sizeof(enemy_t));

    if (bacteria == NULL)
        return;
    bacteria->texture = sfTexture_createFromFile("assets/sprites/ducky.png", NULL);
    bacteria->rect = (sfIntRect) {0, 32, 32, 32};
    bacteria->scale = (sfVector2f) {7, 7};
    bacteria->sprite = sfSprite_create();
    bacteria->lost_timer = delay;
    sfSprite_setScale(bacteria->sprite, bacteria->scale);
    sfSprite_setTexture(bacteria->sprite, bacteria->texture, sfTrue);
    sfSprite_setTextureRect(bacteria->sprite, bacteria->rect);
    add_linkedlist(game, bacteria);
}

void create_ennemy(ennemies_t type, game_t *game, float delay, sfVector2f pos)
{
    switch (type) {
        case BACTERIA:
            create_bacteria(game, delay, pos);
            break;
        case TUNG_SAHUR:
            create_tung_sahur(game, delay, pos);
            break;
        default:
            break;
    }
}
