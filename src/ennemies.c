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

static void create_bacteria(game_t *game, float delay, sfVector2f pos)
{
    enemy_t *bacteria = malloc(sizeof(enemy_t));

    if (bacteria == NULL)
        return;
    bacteria->position = pos;
    bacteria->texture = sfTexture_createFromFile("assets/sprites/ducky.png", NULL);
    bacteria->rect = (sfIntRect) {0, 32, 32, 32};
    bacteria->scale = (sfVector2f) {800, 800};
    bacteria->sprite = sfSprite_create();
    sfSprite_setScale(bacteria->sprite, bacteria->scale);
    sfSprite_setTexture(bacteria->sprite, bacteria->texture, sfTrue);
    sfSprite_setTextureRect(bacteria->sprite, bacteria->rect);
    sfSprite_setOrigin(bacteria->sprite, VECT {bacteria->rect.width / 2.0f, bacteria->rect.height / 2.0f});
    sfSprite_setPosition(bacteria->sprite, VECT {WINDOW_X / 2.0f, WINDOW_Y / 2.0f});
    add_linkedlist(game, bacteria);
}

static void create_tung_sahur(game_t *game, float delay, sfVector2f pos)
{
    enemy_t *tung_sahur = malloc(sizeof(enemy_t));

    if (tung_sahur == NULL)
        return;
    tung_sahur->position = pos;
    tung_sahur->texture = sfTexture_createFromFile("assets/sprites/ducky.png", NULL);
    tung_sahur->rect = (sfIntRect) {0, 32, 32, 32};
    tung_sahur->scale = (sfVector2f) {7, 7};
    tung_sahur->sprite = sfSprite_create();
    tung_sahur->lost_timer = delay;
    sfSprite_setScale(tung_sahur->sprite, tung_sahur->scale);
    sfSprite_setTexture(tung_sahur->sprite, tung_sahur->texture, sfTrue);
    sfSprite_setTextureRect(tung_sahur->sprite, tung_sahur->rect);
    add_linkedlist(game, tung_sahur);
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

void set_sprite_x(game_t *game, enemy_t *e, float angle_to_enemy)
{
    float relative_angle = angle_to_enemy - game->player->angle;
    float screen_x;

    while (relative_angle < - M_PI)
        relative_angle += 2 * M_PI;
    while (relative_angle > M_PI)
        relative_angle -= 2 * M_PI;
    if (fabs(relative_angle) > FOV / 2)
        return;
    screen_x = ((relative_angle + (FOV / 2)) / FOV) * WINDOW_X;
    sfSprite_setPosition(e->sprite, VECT {screen_x, WINDOW_Y / 2});
}

void draw_enemy(game_t *game, float ray_angle, float wall_dist, int i)
{
    for (enemy_t *e = game->map->enemies; e; e = e->next) {
        if (is_visible(game, e, i))
            sfRenderWindow_drawSprite(game->game_variable.window, e->sprite,
                NULL);
    }
}
