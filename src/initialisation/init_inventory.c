/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

void init_inventory_menu(game_t *game)
{
    inventory_ui_t *inv = &game->ui.inventory_ui;

    inv->selected_index = 0;
    inv->panel = sfRectangleShape_create();
    inv->position = (sfVector2f){100, 100};
    inv->is_visible = false;
    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        inv->ui_items[i].name = NULL;
        inv->ui_items[i].icon = NULL;
        inv->ui_items[i].text_label = NULL;
        inv->ui_items[i].is_selected = false;
        inv->all_inv[i].rect = NULL;
        inv->all_inv[i].text = NULL;
    }
}
