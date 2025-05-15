/*
** EPITECH PROJECT, 2025
** animation
** File description:
** animate selected weapons
*/

#include "game.h"

void create_knife(game_t *game)
{
    weapon_t knife;

    knife.texture = sfTexture_createFromFile(
    "assets/sprites/knife.png", NULL);
    knife.rect = (sfIntRect) {0, 0, 320, 347};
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
    sfRenderWindow_drawSprite(game->game_variable.window, knife.sprite, NULL);
}

void create_weapon(which_item_t type, game_t *game)
{
    switch (type) {
        case KNIFE:
            create_knife(game);
            break;
        // case GUN:
        //     game->ui.gun = create_gun(game);
        //     break;
        default:
            break;
    }
}

void move_rect(sfIntRect *rect, int nb_frames)
{
    int max_rect = rect->width * nb_frames;

    rect->left += rect->width;
    if (max_rect <= rect->left)
        rect->left = 0;
}

void launch_animation(weapon_t *weapon, which_item_t type)
{
    move_rect(&weapon->rect, weapon->nb_frames);
}
