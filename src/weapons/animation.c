/*
** EPITECH PROJECT, 2025
** animation
** File description:
** animate selected weapons
*/

#include "game.h"

void move_rect(sfIntRect *rect, int nb_frames)
{
    int max_rect = rect->width * nb_frames;

    rect->left += rect->width;
    if (max_rect <= rect->left)
        rect->left = 0;
}

void draw_weapon(game_t *game, weapon_t *weapon)
{
    if (game->is_attacking &&
        is_clock_good(&game->game_variable.weapons_clock, 0.05)) {
        move_rect(&weapon->rect, weapon->nb_frames);
        sfSprite_setTextureRect(weapon->sprite, weapon->rect);
        if (weapon->rect.left == 0) {
            move_rect(&weapon->rect, weapon->nb_frames);
            game->is_attacking = false;
        }
    }
    sfRenderWindow_drawSprite(game->game_variable.window,
        game->ui.knife.sprite, NULL);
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
    sfSprite_setPosition(knife.sprite, knife.position);
    sfSprite_setScale(knife.sprite, knife.scale);
    sfSprite_setTexture(knife.sprite, knife.texture, sfTrue);
    sfSprite_setTextureRect(knife.sprite, knife.rect);
    sfSprite_setOrigin(knife.sprite, VECT {knife.rect.width / 2.0f,
    knife.rect.height});
    game->ui.knife = knife;
}

void update_score(game_t *game)
{
    game->game_variable.score += 1;
    if (game->narrative.chapter == 5) {
        snprintf(game->narrative.objectif, 64,
            "Kill %d/20 Thung Thung Sahur", game->game_variable.score);
        sfText_setString(game->ui.pause_menu_ui.objective_ui.objective_text,
            game->narrative.objectif);
    }
}

void update_timer(game_t *game)
{
    char timer[32];

    game->game_variable.seconds += 1;
    snprintf(timer, sizeof(timer), "Time: %d", game->game_variable.seconds);
    create_screen_msg(game, timer, 0.999f);
}
