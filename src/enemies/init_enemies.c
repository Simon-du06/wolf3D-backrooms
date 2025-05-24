/*
** EPITECH PROJECT, 2025
** enemies
** File description:
** contain what is needed to animate ennemies and display them
*/

#include "game.h"

static void add_linkedlist(game_t *game, enemy_t *entity)
{
    entity->next = game->info_level.enemies;
    game->info_level.enemies = entity;
}

void create_enemy(ennemies_t type, game_t *game, float delay, sfVector2f pos)
{
    switch (type) {
        case BACTERIA:
            create_bacteria(game, delay, pos);
            break;
        case TUNG_SAHUR:
            create_tung_sahur(game, delay, pos);
            break;
        case ENTITY_BULLET:
            create_bullet(game, pos);
        default:
            break;
    }
}

void create_bacteria(game_t *game, float delay,
    sfVector2f pos)
{
    enemy_t *bacteria = malloc(sizeof(enemy_t));

    if (bacteria == NULL)
        return;
    bacteria->position = pos;
    bacteria->texture = game->bacteria_texture;
    bacteria->rect = (sfIntRect) {0, 0, 512, 768};
    bacteria->scale = (sfVector2f) {15, 15};
    bacteria->sprite = sfSprite_create();
    bacteria->nb_frames = 4;
    bacteria->type = BACTERIA;
    bacteria->speed = 0.8f;
    sfSprite_setScale(bacteria->sprite, bacteria->scale);
    sfSprite_setTexture(bacteria->sprite, bacteria->texture, sfTrue);
    sfSprite_setTextureRect(bacteria->sprite, bacteria->rect);
    sfSprite_setOrigin(bacteria->sprite, VECT {bacteria->rect.width / 2.0f,
    bacteria->rect.height / 2.0f});
    add_linkedlist(game, bacteria);
}

void create_tung_sahur(game_t *game, float delay, sfVector2f pos)
{
    enemy_t *tung_sahur = malloc(sizeof(enemy_t));

    if (tung_sahur == NULL)
        return;
    tung_sahur->position = pos;
    tung_sahur->texture = game->tung_sahur_texture;
    tung_sahur->rect = (sfIntRect) {0, 1024, 1024, 1024};
    tung_sahur->scale = (sfVector2f) {20, 20};
    tung_sahur->sprite = sfSprite_create();
    tung_sahur->lost_timer = delay;
    tung_sahur->nb_frames = 8;
    tung_sahur->type = TUNG_SAHUR;
    tung_sahur->speed = 0.75f;
    sfSprite_setScale(tung_sahur->sprite, tung_sahur->scale);
    sfSprite_setTexture(tung_sahur->sprite, tung_sahur->texture, sfTrue);
    sfSprite_setTextureRect(tung_sahur->sprite, tung_sahur->rect);
    sfSprite_setOrigin(tung_sahur->sprite, VECT {tung_sahur->rect.width / 2.0f,
    tung_sahur->rect.height / 2.0f});
    add_linkedlist(game, tung_sahur);
}

static void init_other(enemy_t *bullet)
{
    bullet->speed = 1.0f;
    bullet->next = NULL;
    bullet->state = ENEMY_IDLE;
    bullet->detection_radius = 0.0f;
    bullet->chase_speed = 0.0f;
    bullet->lost_timer = 0.0f;
    bullet->is_active = true;
}

void create_bullet(game_t *game, sfVector2f pos)
{
    enemy_t *bullet = malloc(sizeof(enemy_t));

    if (bullet == NULL)
        return;
    memset(bullet, 0, sizeof(enemy_t));
    bullet->position = pos;
    bullet->scale = (sfVector2f) {5, 5};
    bullet->texture = game->bullet_texture;
    bullet->rect = (sfIntRect) {0, 30, 30, 30};
    bullet->scale = (sfVector2f) {4, 4};
    bullet->sprite = sfSprite_create();
    bullet->nb_frames = 8;
    bullet->target_position = VECT {cos(game->player->angle),
        sin(game->player->angle)};
    bullet->type = ENTITY_BULLET;
    init_other(bullet);
    sfSprite_setScale(bullet->sprite, bullet->scale);
    sfSprite_setTexture(bullet->sprite, bullet->texture, sfTrue);
    add_linkedlist(game, bullet);
}
