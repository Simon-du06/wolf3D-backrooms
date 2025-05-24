/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

void set_text(game_t *game, inventory_ui_t *inv, inv_params_t p, int i)
{
    float text_size = p.slot_size * 0.3f;

    sfRectangleShape_setSize(inv->all_inv[i].rect,
        (sfVector2f){p.slot_size, p.slot_size});
    sfRectangleShape_setFillColor(inv->all_inv[i].rect,
        sfColor_fromRGBA(50, 50, 60, 200));
    sfRectangleShape_setOutlineThickness(inv->all_inv[i].rect,
        p.slot_size * 0.015f);
    sfRectangleShape_setOutlineColor(inv->all_inv[i].rect,
        sfColor_fromRGBA(100, 100, 120, 255));
    inv->ui_items[i].icon = NULL;
    inv->ui_items[i].texture = NULL;
    inv->all_inv[i].text = sfText_create();
    sfText_setFont(inv->all_inv[i].text, game->ui.font);
    sfText_setString(inv->all_inv[i].text, "");
    sfText_setCharacterSize(inv->all_inv[i].text, text_size);
    sfText_setColor(inv->all_inv[i].text,
        sfColor_fromRGBA(200, 200, 200, 255));
}

void fill_each_item(game_t *game, int i, inv_params_t p)
{
    float x = p.grid_start_x + (i % 5) * (p.slot_size + p.slot_gap_h);
    float y = p.grid_start_y + (i / 5) * (p.slot_size + p.slot_gap_v);
    inventory_ui_t *inv = &game->ui.inventory_ui;
    sfFloatRect textBounds;

    inv->all_inv[i].rect = sfRectangleShape_create();
    sfRectangleShape_setPosition(inv->all_inv[i].rect, (sfVector2f){x, y});
    set_text(game, inv, p, i);
    textBounds = sfText_getLocalBounds(inv->all_inv[i].text);
    sfText_setPosition(inv->all_inv[i].text, (sfVector2f){
        x + (p.slot_size - textBounds.width) / 2,
        y + (p.slot_size - textBounds.height) / 2 - textBounds.top / 2});
}

void init_all_rect(game_t *game, sfVector2u window_size)
{
    float panel_width = window_size.x * 0.36f;
    float panel_height = window_size.y * 0.35f;
    float panel_x = (window_size.x - panel_width) / 2.0f;
    float panel_y = (window_size.y - panel_height) / 2.0f;
    int rows = (MAX_INVENTORY_ITEMS + 5 - 1) / 5;
    float grid_width = panel_width - (2 * panel_width * 0.04f);
    float grid_height = panel_height - (2 * panel_height * 0.06f);
    float slot_gap_v = grid_height * 0.02f;
    float available_width = grid_width - (grid_width * 0.02f * (5 - 1));
    float available_height = grid_height - (slot_gap_v * (rows - 1));
    float slot_size = (available_width / 5 < available_height / rows) ?
    available_width / 5 : available_height / rows;
    float grid_start_x = panel_x + (panel_width - (5 * slot_size +
        (5 - 1) * grid_width * 0.02f)) / 2;
    float grid_start_y = panel_y + (panel_height - (rows * slot_size +
        (rows - 1) * slot_gap_v)) / 2;

    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++)
        fill_each_item(game, i, (inv_params_t){grid_start_x, grid_start_y,
            slot_size, grid_width * 0.02f, slot_gap_v});
}

static void fill_item(game_t *game)
{
    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        if (game->ui.inventory_ui.ui_items[i].id == 1) {
            add_item_at(game, BOOK, i);
        }
        if (game->ui.inventory_ui.ui_items[i].id == 2) {
            add_item_at(game, KNIFE, i);
        }
        if (game->ui.inventory_ui.ui_items[i].id == 3) {
            add_item_at(game, GUN, i);
        }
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

    inv->selected_id = -1;
    inv->panel = sfRectangleShape_create();
    sfRectangleShape_setPosition(inv->panel, (sfVector2f){panel_x, panel_y});
    sfRectangleShape_setSize(inv->panel,
        (sfVector2f){panel_width, panel_height});
    sfRectangleShape_setFillColor(inv->panel,
        sfColor_fromRGBA(30, 30, 40, 220));
    sfRectangleShape_setOutlineThickness(inv->panel, 2.0f);
    sfRectangleShape_setOutlineColor(inv->panel,
        sfColor_fromRGBA(80, 80, 100, 255));
    init_all_rect(game, window_size);
    fill_item(game);
    inv->is_visible = false;
}

void init_volume_minus_button(volume_ui_t *vol_ui, game_t *game,
    panel_info_t *info, float btn_y)
{
    float btn_width = info->width * 0.18f;
    float btn_height = info->height * 0.16f;
    float btn_minus_x = info->x + info->width * 0.18f;

    vol_ui->minus = create_button((sfVector2i){0, 0},
        (sfVector2i){0, 0}, "-", game);
    sfRectangleShape_setSize(vol_ui->minus.rect,
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->minus.rect,
        (sfVector2f){btn_minus_x, btn_y});
    sfText_setCharacterSize(vol_ui->minus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->minus.text,
        (sfVector2f){btn_minus_x + btn_width / 4, btn_y});
}
