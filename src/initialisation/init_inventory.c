/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

void fill_each_item(game_t *game, int i, inv_params_t p)
{
    int row = i / 5;
    int col = i % 5;
    float x = p.grid_start_x + col * (p.slot_size + p.slot_gap_h);
    float y = p.grid_start_y + row * (p.slot_size + p.slot_gap_v);
    inventory_ui_t *inv = &game->ui.inventory_ui;

    inv->all_inv[i].rect = sfRectangleShape_create();
    sfRectangleShape_setPosition(inv->all_inv[i].rect, (sfVector2f){x, y});
    sfRectangleShape_setSize(inv->all_inv[i].rect, (sfVector2f){p.slot_size, p.slot_size});
    sfRectangleShape_setFillColor(inv->all_inv[i].rect, sfColor_fromRGBA(50, 50, 60, 200));
    sfRectangleShape_setOutlineThickness(inv->all_inv[i].rect, p.slot_size * 0.015f);
    sfRectangleShape_setOutlineColor(inv->all_inv[i].rect, sfColor_fromRGBA(100, 100, 120, 255));
    inv->ui_items[i].icon = NULL;
    inv->ui_items[i].texture = NULL;
    inv->all_inv[i].text = sfText_create();
    sfText_setFont(inv->all_inv[i].text, game->ui.font);
    sfText_setString(inv->all_inv[i].text, "");
    float text_size = p.slot_size * 0.3f;
    sfText_setCharacterSize(inv->all_inv[i].text, text_size);
    sfText_setColor(inv->all_inv[i].text, sfColor_fromRGBA(200, 200, 200, 255));
    sfFloatRect textBounds = sfText_getLocalBounds(inv->all_inv[i].text);
    sfText_setPosition(inv->all_inv[i].text, (sfVector2f){
        x + (p.slot_size - textBounds.width) / 2,
        y + (p.slot_size - textBounds.height) / 2 - textBounds.top/2});
    inv->ui_items[i].id = -1;
}

void init_all_rect(game_t *game, sfVector2u window_size)
{
    int columns = 5;
    float panel_width = window_size.x * 0.36f;
    float panel_height = window_size.y * 0.35f;
    float panel_x = (window_size.x - panel_width) / 2.0f;
    float panel_y = (window_size.y - panel_height) / 2.0f;
    int rows = (MAX_INVENTORY_ITEMS + columns - 1) / columns;
    float grid_width = panel_width - (2 * panel_width * 0.04f);
    float grid_height = panel_height - (2 * panel_height * 0.06f);
    float slot_gap_h = grid_width * 0.02f;
    float slot_gap_v = grid_height * 0.02f;
    float available_width = grid_width - (slot_gap_h * (columns - 1));
    float available_height = grid_height - (slot_gap_v * (rows - 1));
    float slot_size = (available_width / columns < available_height / rows) ?
                        available_width / columns : available_height / rows;
    float grid_start_x = panel_x + (panel_width - (columns * slot_size + (columns - 1) * slot_gap_h)) / 2;
    float grid_start_y = panel_y + (panel_height - (rows * slot_size + (rows - 1) * slot_gap_v)) / 2;

    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        fill_each_item(game, i, (inv_params_t){grid_start_x, grid_start_y,
            slot_size, slot_gap_h, slot_gap_v});
    }
}

void init_inventory_menu(game_t *game)
{
    inventory_ui_t *inv = &game->ui.inventory_ui;
    sfVector2u window_size = game->game_variable.size_window;
    float panel_width = window_size.x * 0.36f;
    float panel_height = window_size.y * 0.35f;
    float panel_x = (window_size.x - panel_width) / 2.0f;
    float panel_y = (window_size.y - panel_height) / 2.0f;
    
    inv->selected_id = 0;
    inv->panel = sfRectangleShape_create();
    sfRectangleShape_setPosition(inv->panel, (sfVector2f){panel_x, panel_y});
    sfRectangleShape_setSize(inv->panel, (sfVector2f){panel_width, panel_height});
    sfRectangleShape_setFillColor(inv->panel, sfColor_fromRGBA(30, 30, 40, 220));
    sfRectangleShape_setOutlineThickness(inv->panel, 2.0f);
    sfRectangleShape_setOutlineColor(inv->panel, sfColor_fromRGBA(80, 80, 100, 255));
    init_all_rect(game, window_size);
    inv->is_visible = false;
}
