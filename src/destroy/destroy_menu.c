/*
** EPITECH PROJECT, 2025
** destroy_ui
** File description:
** Functions to destroy UI elements for Wolf3D (Backrooms)
*/

#include "game.h"

void destroy_button(button_t *btn)
{
    if (!btn)
        return;
    if (btn->rect)
        sfRectangleShape_destroy(btn->rect);
    if (btn->text)
        sfText_destroy(btn->text);
    if (btn->help_text)
        sfText_destroy(btn->help_text);
    if (btn->help_rect)
        sfRectangleShape_destroy(btn->help_rect);
    btn->rect = NULL;
    btn->text = NULL;
    btn->help_text = NULL;
    btn->help_rect = NULL;
}

void destroy_main_menu(game_t *game)
{
    main_menu_t *menu = &game->ui.main_menu;

    sfSprite_destroy(menu->background_s);
    sfTexture_destroy(menu->background_t);
    sfText_destroy(menu->title);
    menu->background_s = NULL;
    menu->background_t = NULL;
    menu->title = NULL;
    destroy_button(&menu->play);
    destroy_button(&menu->settings);
    destroy_button(&menu->quit);
}

void destroy_pause_menu(game_t *game)
{
    pause_menu_t *pause_ui = &game->ui.pause_menu_ui;
    objective_ui_t *obj = &pause_ui->objective_ui;

    destroy_button(&pause_ui->resume);
    destroy_button(&pause_ui->objective);
    destroy_button(&pause_ui->settings);
    destroy_button(&pause_ui->quit);
    sfRectangleShape_destroy(&pause_ui->panel);
    sfText_destroy(&pause_ui->title);
    sfRectangleShape_destroy(obj->panel);
    sfText_destroy(obj->title);
    sfText_destroy(obj->chapter_text);
    sfText_destroy(obj->objective_label);
    sfText_destroy(obj->objective_text);
    destroy_button(&obj->back);
    obj->panel = NULL;
    obj->title = NULL;
    obj->chapter_text = NULL;
    obj->objective_label = NULL;
    obj->objective_text = NULL;
}

void destroy_settings_menu(game_t *game)
{
    settings_ui_t *set = &game->ui.settings_ui;

    if (set->panel)
        sfRectangleShape_destroy(set->panel);
    if (set->title)
        sfText_destroy(set->title);
    destroy_button(&set->volume);
    destroy_button(&set->sensitivity);
    destroy_button(&set->resolution);
    destroy_button(&set->back);
}

static void destroy_resolution_menu(game_t *game)
{
    resolution_ui_t *res = &game->ui.resolution_ui;

    if (res->panel)
        sfRectangleShape_destroy(res->panel);
    if (res->title)
        sfText_destroy(res->title);
    destroy_button(&res->res_1920);
    destroy_button(&res->res_800);
    destroy_button(&res->back);
}

static void destroy_volume_menu(game_t *game)
{
    volume_ui_t *vol = &game->ui.volume_ui;

    if (vol->panel)
        sfRectangleShape_destroy(vol->panel);
    if (vol->title)
        sfText_destroy(vol->title);
    if (vol->sfx_label)
        sfText_destroy(vol->sfx_label);
    if (vol->value_text)
        sfText_destroy(vol->value_text);
    if (vol->sfx_value_text)
        sfText_destroy(vol->sfx_value_text);
    destroy_button(&vol->minus);
    destroy_button(&vol->plus);
    destroy_button(&vol->sfx_minus);
    destroy_button(&vol->sfx_plus);
    destroy_button(&vol->back);
}

static void destroy_sensitivity_menu(game_t *game)
{
    sensitivity_ui_t *sens = &game->ui.sensitivity_ui;

    if (sens->panel)
        sfRectangleShape_destroy(sens->panel);
    if (sens->title)
        sfText_destroy(sens->title);
    if (sens->value_text)
        sfText_destroy(sens->value_text);
    destroy_button(&sens->minus);
    destroy_button(&sens->plus);
    destroy_button(&sens->back);
}

static void destroy_inventory_menu(game_t *game)
{
    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        if (game->ui.inventory_ui.ui_items[i].icon)
            sfSprite_destroy(game->ui.inventory_ui.ui_items[i].icon);
        if (game->ui.inventory_ui.ui_items[i].texture)
            sfTexture_destroy(game->ui.inventory_ui.ui_items[i].texture);
        if (game->ui.inventory_ui.all_inv[i].rect)
            sfRectangleShape_destroy(game->ui.inventory_ui.all_inv[i].rect);
        if (game->ui.inventory_ui.all_inv[i].text)
            sfText_destroy(game->ui.inventory_ui.all_inv[i].text);
    }
    if (game->ui.inventory_ui.panel)
        sfRectangleShape_destroy(game->ui.inventory_ui.panel);
}

void destroy_all_ui_menus(game_t *game)
{
    destroy_main_menu(game);
    destroy_pause_menu(game);
    destroy_settings_menu(game);
    destroy_resolution_menu(game);
    destroy_volume_menu(game);
    destroy_sensitivity_menu(game);
    destroy_inventory_menu(game);
    sfRectangleShape_destroy(game->transition.rect);
}
