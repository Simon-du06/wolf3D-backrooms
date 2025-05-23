/*
** EPITECH PROJECT, 2025
** enemies
** File description:
** contain what is needed to animate ennemies and display them
*/

#include "game.h"

void add_linkedlist(game_t *game, enemy_t *entity)
{
    entity->next = game->info_level.enemies;
    game->info_level.enemies = entity;
}

static void create_bacteria(game_t *game, float delay, sfVector2f pos)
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

static void create_tung_sahur(game_t *game, float delay, sfVector2f pos)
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

void create_bullet(game_t *game, sfVector2f pos)
{
    enemy_t *bullet = malloc(sizeof(enemy_t));

    if (bullet == NULL)
        return;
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
    sfSprite_setScale(bullet->sprite, bullet->scale);
    sfSprite_setTexture(bullet->sprite, bullet->texture, sfTrue);
    add_linkedlist(game, bullet);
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

void set_sprite_x(game_t *game, enemy_t *e, float angle_to_enemy)
{
    float relative_angle = angle_to_enemy - game->player->angle;
    float screen_x;
    sfVector2u win = game->game_variable.size_window;

    while (relative_angle < - M_PI)
        relative_angle += 2 * M_PI;
    while (relative_angle > M_PI)
        relative_angle -= 2 * M_PI;
    if (fabs(relative_angle) > FOV)
        return;
    screen_x = ((relative_angle + (FOV / 2)) / FOV) * win.x;
    sfSprite_setPosition(e->sprite, VECT {screen_x, win.y / 2});
}

static int is_hitting_enemy(game_t *game, enemy_t *e)
{
    for (enemy_t *all = game->info_level.enemies; all; all = all->next) {
        if (all->type == ENTITY_BULLET)
            continue;
        if ((all->position.x - 10 < e->position.x &&
            all->position.x + 10 > e->position.x) &&
            (all->position.y - 10 < e->position.y &&
            all->position.y + 10 > e->position.y)) {
            create_and_add_event(game, (void *)&all->position, 0.0f,
            EVENT_DEL_ENEMY);
            update_score(game, e);
            return 1;
        }
    }
    return 0;
}

static void update_bullet(game_t *game, enemy_t *e)
{
    e->position.x += e->target_position.x * 10;
    e->position.y += e->target_position.y * 10;
    if (!is_visible(game, e))
        return;
    if (is_wall(game->room_manager, e->position.x, e->position.y, game) ||
        is_hitting_enemy(game, e)) {
        create_and_add_event(game, (void *)&e->position, 0.0f,
        EVENT_DEL_ENEMY);
    } else {
        sfRenderWindow_drawSprite(game->game_variable.window, e->sprite,
        NULL);
    }
}

static void update_sprite(game_t *game, enemy_t *e)
{
    int max_value = e->rect.width * e->nb_frames;

    if (!is_clock_good(&game->game_variable.sprite_clock, 0.1))
        return;
    e->rect.left += e->rect.width;
    if (max_value <= e->rect.left)
        e->rect.left = 0;
    sfSprite_setTextureRect(e->sprite, e->rect);
}

static int is_enemy_near(game_t *game, enemy_t *e)
{
    if ((game->player->x - 10 < e->position.x &&
    game->player->x + 10 > e->position.x) &&
    (game->player->y - 10 < e->position.y &&
    game->player->y + 10 > e->position.y)) {
        return 1;
    } else {
        return 0;
    }
}

static void check_if_degat(game_t *game, enemy_t *e)
{
    if (is_enemy_near(game, e) &&
    is_clock_good(&game->game_variable.degat_clock, 0.5f)) {
        if (game->game_variable.health != 0 && e->type != ENTITY_BULLET)
            game->game_variable.health -= 10;
    }
}

void draw_enemy(game_t *game, float ray_angle, float wall_dist)
{
    if (game == NULL || game->info_level.enemies == NULL)
        return;
    for (enemy_t *e = game->info_level.enemies; e; e = e->next) {
        check_if_degat(game, e);
        if (e->type == ENTITY_BULLET) {
            update_bullet(game, e);
            continue;
        }
        if (is_visible(game, e)) {
            update_sprite(game, e);
            sfRenderWindow_drawSprite(game->game_variable.window, e->sprite,
            NULL);
        }
    }
}

static int delete_head_enemy(game_t *game, ennemies_t type)
{
    enemy_t *current = game->info_level.enemies;

    if (!current || !type)
        return 0;
    if (current->type == type) {
        game->info_level.enemies = current->next;
        sfSprite_destroy(current->sprite);
        free(current);
        return 1;
    }
    return 0;
}

static void delete_enemy_in_list(game_t *game, ennemies_t type)
{
    enemy_t *current = game->info_level.enemies;
    enemy_t *prev = NULL;

    if (!current || !type)
        return;
    prev = current;
    current = current->next;
    while (current) {
        if (current->type == type) {
            prev->next = current->next;
            sfSprite_destroy(current->sprite);
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void delete_all_enemy_by(game_t *game, ennemies_t type)
{
    if (delete_head_enemy(game, type))
        return;
    delete_enemy_in_list(game, type);
}
