/*
** EPITECH PROJECT, 2025
** enemies
** File description:
** contain what is needed to animate ennemies and display them
*/

#include "game.h"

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
            update_score(game, all);
            create_and_add_event(game, (void *)&all->position, 0.0f,
            EVENT_DEL_ENEMY);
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
    int max_value = e->rect.size.x * e->nb_frames;

    if (!is_clock_good(&game->game_variable.sprite_clock, 0.1))
        return;
    e->rect.position.x += e->rect.size.x;
    if (max_value <= e->rect.position.x)
        e->rect.position.x = 0;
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
    is_clock_good(&game->game_variable.degat_clock, 0.5f) &&
    !game->is_in_pause) {
        if (game->game_variable.health != 0 && e->type != ENTITY_BULLET)
            game->game_variable.health -= 10;
        if (game->game_variable.health <= 0) {
            handle_player_death(game);
        }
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
