/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

static void setting_pos(game_t *game, int i)
{
    sfFloatRect slot_bounds =
    sfRectangleShape_getGlobalBounds(game->ui.inventory_ui.all_inv[i].rect);
    sfFloatRect sprite_bounds =
    sfSprite_getGlobalBounds(game->ui.inventory_ui.ui_items[i].icon);
    sfVector2f slot_pos =
    sfRectangleShape_getPosition(game->ui.inventory_ui.all_inv[i].rect);
    float pos_x = slot_pos.x +
    (slot_bounds.width - sprite_bounds.width) / 2.0f;
    float pos_y = slot_pos.y +
    (slot_bounds.height - sprite_bounds.height) / 2.0f;

    sfSprite_setPosition(game->ui.inventory_ui.ui_items[i].icon,
        (sfVector2f){pos_x, pos_y});
}

static float setting_scale(game_t *game, int i)
{
    sfVector2u texture_size = sfTexture_getSize(
        game->ui.inventory_ui.ui_items[i].texture);
    sfFloatRect slot_bounds = sfRectangleShape_getGlobalBounds(
        game->ui.inventory_ui.all_inv[i].rect);
    float scale_x = (slot_bounds.width * 0.8f) / texture_size.x;
    float scale_y = (slot_bounds.height * 0.8f) / texture_size.y;
    float scale = (scale_x < scale_y) ? scale_x : scale_y;

    sfSprite_setScale(game->ui.inventory_ui.ui_items[i].icon,
        (sfVector2f){scale, scale});
    return scale;
}

static void add_book(game_t *game, int i)
{
    game->ui.inventory_ui.ui_items[i].id = 1;
    game->ui.inventory_ui.ui_items[i].texture = sfTexture_createFromFile(
        "./assets/textures/book.png", NULL);
    game->ui.inventory_ui.ui_items[i].icon = sfSprite_create();
    sfSprite_setTexture(game->ui.inventory_ui.ui_items[i].icon,
        game->ui.inventory_ui.ui_items[i].texture, sfTrue);
    setting_scale(game, i);
    setting_pos(game, i);
}

static void add_knife(game_t *game, int i)
{
    game->ui.inventory_ui.ui_items[i].id = 2;
    game->ui.inventory_ui.ui_items[i].texture = sfTexture_createFromFile(
        "./assets/textures/knifeitem.png", NULL);
    game->ui.inventory_ui.ui_items[i].icon = sfSprite_create();
    sfSprite_setTexture(game->ui.inventory_ui.ui_items[i].icon,
        game->ui.inventory_ui.ui_items[i].texture, sfTrue);
    setting_scale(game, i);
    setting_pos(game, i);
}

static void add_gun(game_t *game, int i)
{
    float scale = 6.0;

    game->ui.inventory_ui.ui_items[i].id = 3;
    game->ui.inventory_ui.ui_items[i].texture = sfTexture_createFromFile(
        "./assets/sprites/pistol.png", NULL);
    game->ui.inventory_ui.ui_items[i].icon = sfSprite_create();
    sfSprite_setTexture(game->ui.inventory_ui.ui_items[i].icon,
        game->ui.inventory_ui.ui_items[i].texture, sfTrue);
    sfSprite_setTextureRect(game->ui.inventory_ui.ui_items[i].icon,
        (sfIntRect) {555, 0, 60, 60});
    scale = setting_scale(game, i);
    sfSprite_setScale(game->ui.inventory_ui.ui_items[i].icon,
        VECT {scale * 11, scale * 11});
    setting_pos(game, i);
}

void add_item_at(game_t *game, which_item_t item, int i)
{
    switch (item) {
    case BOOK:
        add_book(game, i);
        break;
    case KNIFE:
        add_knife(game, i);
        break;
    case GUN:
        add_gun(game, i);
    default:
        break;
    }
}

void add_item_to_inv(game_t *game, which_item_t item)
{
    int i = 0;

    for (i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        if (game->ui.inventory_ui.ui_items[i].id == -1) {
            add_item_at(game, item, i);
            return;
        }
    }
    create_screen_msg(game, "Inventory is full!", 2.0f);
}
