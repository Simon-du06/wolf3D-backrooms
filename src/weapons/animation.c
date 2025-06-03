/*
** EPITECH PROJECT, 2025
** animation
** File description:
** animate selected weapons
*/

#include "game.h"

static void move_rect(sfIntRect *rect, int nb_frames)
{
    int max_rect = rect->width * nb_frames;

    rect->left += rect->width;
    if (max_rect <= rect->left)
        rect->left = 0;
}

static void animate_gun(game_t *game, weapon_t *weapon)
{
    if (weapon->type == GUN && weapon->rect.left == 0) {
        sfMusic_play(game->sound_effects.gunshot);
        create_enemy(ENTITY_BULLET, game, 0.0f,
        VECT {game->player->x, game->player->y});
    }
}

static void gun_shoot(game_t *game, weapon_t *weapon)
{
    if (weapon->type == GUN && weapon->nb_bullets == 0) {
        sfMusic_play(game->sound_effects.empty);
        game->is_attacking = false;
        return;
    }
    move_rect(&weapon->rect, weapon->nb_frames);
    sfSprite_setTextureRect(weapon->sprite, weapon->rect);
    animate_gun(game, weapon);
    if (weapon->rect.left == 0) {
        game->is_attacking = false;
        if (weapon->type == GUN)
            weapon->nb_bullets -= 1;
    }
}

static bool gun_reload(game_t *game, weapon_t *weapon)
{
    if (game->is_reloading == false || weapon->type != GUN)
        return false;
    if (weapon->rect.left == 0)
        sfMusic_play(game->sound_effects.reload);
    weapon->rect.top = weapon->rect.height;
    move_rect(&weapon->rect, weapon->nb_frames);
    sfSprite_setTextureRect(weapon->sprite, weapon->rect);
    if (weapon->rect.left == 0) {
        weapon->nb_bullets = 6;
        weapon->rect.top = 0;
        game->is_reloading = false;
    }
    return true;
}

void draw_weapon(game_t *game, weapon_t *weapon, float delay)
{
    bool can_reload = (game->is_reloading && weapon->type == GUN);

    if ((game->is_attacking || can_reload) &&
    is_clock_good(&game->game_variable.weapons_clock,
    (can_reload) ? delay * 2.0 : delay)) {
        if (!gun_reload(game, weapon))
            gun_shoot(game, weapon);
    }
    sfRenderWindow_drawSprite(game->game_variable.window,
        weapon->sprite, NULL);
}

void create_knife(game_t *game)
{
    weapon_t knife;

    knife.texture = sfTexture_createFromFile(
    "assets/sprites/knife.png", NULL);
    knife.rect = (sfIntRect) {0, 0, 408, 612};
    knife.position = VECT {game->game_variable.size_window.x / 2,
        game->game_variable.size_window.y};
    knife.scale = (sfVector2f) {0.6, 0.6};
    knife.sprite = sfSprite_create();
    knife.nb_frames = 4;
    knife.type = KNIFE;
    sfSprite_setPosition(knife.sprite, knife.position);
    sfSprite_setScale(knife.sprite, knife.scale);
    sfSprite_setTexture(knife.sprite, knife.texture, sfTrue);
    sfSprite_setTextureRect(knife.sprite, knife.rect);
    sfSprite_setOrigin(knife.sprite, VECT {knife.rect.width / 2.0f,
    knife.rect.height});
    game->ui.knife = knife;
}

void create_gun(game_t *game)
{
    weapon_t gun;

    gun.texture = sfTexture_createFromFile(
    "assets/sprites/pistol.png", NULL);
    gun.rect = (sfIntRect) {0, 0, 110, 183};
    gun.position = VECT {game->game_variable.size_window.x / 2,
        game->game_variable.size_window.y};
    gun.scale = (sfVector2f) {2, 2};
    gun.sprite = sfSprite_create();
    gun.nb_frames = 5;
    gun.nb_bullets = 6;
    gun.type = GUN;
    sfSprite_setPosition(gun.sprite, gun.position);
    sfSprite_setScale(gun.sprite, gun.scale);
    sfSprite_setTexture(gun.sprite, gun.texture, sfTrue);
    sfSprite_setTextureRect(gun.sprite, gun.rect);
    sfSprite_setOrigin(gun.sprite, VECT {gun.rect.width / 2.0f - 75,
    gun.rect.height});
    game->ui.gun = gun;
}

void update_score(game_t *game, enemy_t *e)
{
    char *buffer = malloc(sizeof(char) * 65);

    if (e->type != TUNG_SAHUR)
        return;
    game->game_variable.score += 1;
    if (game->narrative.chapter == 5) {
        snprintf(buffer, 64,
            "Kill %d/10 Thung Thung Sahur", game->game_variable.score);
        sfText_setString(game->ui.pause_menu_ui.objective_ui.objective_text,
            buffer);
        free(buffer);
    }
}

void update_timer(game_t *game)
{
    char timer[32];
    sfFloatRect bounds;

    game->game_variable.seconds += 1;
    snprintf(timer, sizeof(timer), "Time: %d", game->game_variable.seconds);
    sfText_setFont(game->ui.pl_ui.timer, game->ui.font);
    sfText_setString(game->ui.pl_ui.timer, timer);
    bounds = sfText_getLocalBounds(game->ui.pl_ui.timer);
    sfText_setPosition(game->ui.pl_ui.timer,
        VECT {game->game_variable.size_window.x - bounds.width - 10, 0});
}
