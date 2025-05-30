/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

void render_map(sfRenderWindow *window, game_t *game)
{
    draw_floor_and_ceiling(window, game);
    cast_all_rays(game);
    if (game->ui.inventory_ui.selected_id == 2)
        draw_weapon(game, &game->ui.knife, 0.05);
    else if (game->ui.inventory_ui.selected_id == 3) {
        draw_weapon(game, &game->ui.gun, 0.08);
    }
    draw_flashlight(game);
    display_minimap(game);
}

void render_level(game_t *game)
{
    render_map(game->game_variable.window, game);
    render_screen_msg(game);
    if (game->is_in_pause == true) {
        render_pause_menu(game);
        sfClock_restart(game->game_variable.timer_clock);
    }
}

void which_render(game_t *game)
{
    if (game->level > 0) {
        render_level(game);
    } else {
        which_main_menu(game);
    }
}

void update_screen_shake(game_t *game, game_variable_t *var,
    screen_shake_t *shake)
{
    sfVector2f offset;
    sfVector2f center = VECT {var->size_window.x / 2.0f,
        var->size_window.y / 2.0f};
    float curr_intensity = 0;

    if (shake->is_active && is_clock_good(&shake->shake_clock, 0.1)) {
        shake->time_left -= 0.1f;
        if (shake->time_left <= 0) {
            shake->is_active = false;
            sfView_setCenter(var->view, center);
        } else {
            curr_intensity = shake->intensity *
                (1.0f - shake->time_left / shake->duration);
            offset.x = curr_intensity * sin(shake->time_left * 30.0f);
            offset.y = curr_intensity * cos(shake->time_left* 25.0f);
            sfView_setCenter(var->view,
                VECT {center.x + offset.x, center.y + offset.y});
        }
    } else if (game->head.is_moving && is_clock_good(&shake->shake_clock, 0.1))
        sfView_setCenter(var->view, VECT {center.x, center.y + game->head.offset});
    sfRenderWindow_setView(var->window, var->view);
}

static void render_inv(game_t *game)
{
    inventory_ui_t *inv = &game->ui.inventory_ui;

    sfRenderWindow_drawRectangleShape(game->game_variable.window,
        game->ui.inventory_ui.panel, NULL);
    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        sfRenderWindow_drawRectangleShape(game->game_variable.window,
            inv->all_inv[i].rect, NULL);
        sfRenderWindow_drawText(game->game_variable.window,
            inv->all_inv[i].text, NULL);
        if (inv->ui_items[i].id != -1) {
            sfRenderWindow_drawSprite(game->game_variable.window,
            inv->ui_items[i].icon, NULL);
        }
    }
}

static void render_pl_ui(game_t *game)
{
    sfVector2f size;
    sfVector2f pos = sfRectangleShape_getPosition(game->ui.pl_ui.rect_heal);

    if (game->level == MAIN_MENU)
        return;
    size.x = game->ui.pl_ui.og_size.x *
    (float)(game->game_variable.health / 100.0f);
    size.y = game->ui.pl_ui.og_size.y;
    sfRectangleShape_setSize(game->ui.pl_ui.rect_heal, size);
    sfRectangleShape_setPosition(game->ui.pl_ui.rect_heal, pos);
    sfSprite_setPosition(game->ui.pl_ui.healbar_sprite, pos);
    sfRenderWindow_drawRectangleShape(game->game_variable.window,
        game->ui.pl_ui.rect_heal, NULL);
    sfRenderWindow_drawSprite(game->game_variable.window,
        game->ui.pl_ui.healbar_sprite, NULL);
    sfRenderWindow_drawText(game->game_variable.window,
        game->ui.pl_ui.timer, NULL);
    if (game->ui.inventory_ui.is_visible)
        render_inv(game);
}

void render(game_t *game)
{
    sfRenderWindow_clear(game->game_variable.window, sfBlack);
    update_screen_shake(game, &game->game_variable, &game->screen_shake);
    which_render(game);
    render_pl_ui(game);
    render_transition(game);
    sfRenderWindow_display(game->game_variable.window);
}
