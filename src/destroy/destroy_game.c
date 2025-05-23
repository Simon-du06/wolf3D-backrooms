/*
** EPITECH PROJECT, 2025
** destroy
** File description:
** destroy csfml elements
*/

#include "game.h"

void destroy_sprite(game_t *game)
{
    enemy_t *current = game->info_level.enemies;
    enemy_t *tmp;

    while (current) {
        tmp = current;
        sfSprite_destroy(current->sprite);
        current = current->next;
        free(tmp);
    }
}

void destroy_screen_msgs(game_t *game)
{
    screen_msg_t *current = game->all_msg;
    screen_msg_t *next;

    while (current) {
        next = current->next;
        if (current->text)
            sfText_destroy(current->text);
        free(current);
        current = next;
    }
    game->all_msg = NULL;
}

static void destroy_music(game_t *game)
{
    sfMusic_destroy(game->sound_effects.hotel_room);
    sfMusic_destroy(game->sound_effects.main_music);
    sfMusic_destroy(game->sound_effects.elevator);
    sfMusic_destroy(game->sound_effects.click);
    sfMusic_destroy(game->sound_effects.pool_room);
    sfMusic_destroy(game->sound_effects.buzzing);
    sfMusic_destroy(game->sound_effects.gunshot);
}

static void destroy_textures(game_t *game)
{
    all_text_t text = game->all_text;

    sfTexture_destroy(text.level1_wall_1);
    sfTexture_destroy(text.level1_ceiling);
    sfTexture_destroy(text.level1_floor);
    sfTexture_destroy(text.hotel_wall_1);
    sfTexture_destroy(text.elevator);
    sfTexture_destroy(text.hotel_wall_2);
    sfTexture_destroy(text.bookshelve);
    sfTexture_destroy(text.hotel_floor);
    sfTexture_destroy(text.pool_floor);
    sfTexture_destroy(text.pool_wall);
    sfTexture_destroy(text.hotel_ceil);
    sfTexture_destroy(game->bacteria_texture);
    sfTexture_destroy(game->tung_sahur_texture);
    sfTexture_destroy(game->bullet_texture);
    if (game->flashlightShader)
        sfShader_destroy(game->flashlightShader);
    if (game->floor_ceiling_shader) {
        sfShader_destroy(game->floor_ceiling_shader);
        sfRectangleShape_destroy(game->floor_ceiling_rect);
    }
}

static void destroy_clock(game_t *game)
{
    game_variable_t clock = game->game_variable;

    sfClock_destroy(clock.click_clock);
    sfClock_destroy(clock.sprite_clock);
    sfClock_destroy(clock.trans_clock);
    sfClock_destroy(clock.escape_clock);
    sfClock_destroy(clock.screen_clock);
    sfClock_destroy(clock.flashlight_clock);
    sfClock_destroy(clock.weapons_clock);
    sfClock_destroy(clock.timer_clock);
    sfClock_destroy(game->screen_shake.shake_clock);
    sfClock_destroy(clock.degat_clock);
}

static void destroy_narrative(game_t *game)
{
    narrative_event_t *current = game->narrative.quest;
    narrative_event_t *next;

    if (game->narrative.current_chapter)
        free(game->narrative.current_chapter);
    if (game->narrative.objectif)
        free(game->narrative.objectif);
    while (current) {
        next = current->next;
        free(current);
        current = next;
    }
}

void destroy_pl_ui(game_t *game)
{
    if (game->ui.pl_ui.healbar_sprite)
        sfSprite_destroy(game->ui.pl_ui.healbar_sprite);
    if (game->ui.pl_ui.healbar)
        sfTexture_destroy(game->ui.pl_ui.healbar);
    if (game->ui.pl_ui.rect_heal)
        sfRectangleShape_destroy(game->ui.pl_ui.rect_heal);
    if (game->ui.pl_ui.timer)
        sfText_destroy(game->ui.pl_ui.timer);
    if (game->ui.knife.sprite)
        sfSprite_destroy(game->ui.knife.sprite);
    if (game->ui.gun.sprite)
        sfSprite_destroy(game->ui.gun.sprite);
}

static void destroy_inventory_ui(game_t *game)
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

void destroy_game(game_t *game)
{
    if (!game)
        return;
    destroy_room_manager(game->room_manager);
    destroy_all_ui_menus(game);
    destroy_inventory_ui(game);
    destroy_pl_ui(game);
    destroy_screen_msgs(game);
    destroy_sprite(game);
    destroy_narrative(game);
    destroy_textures(game);
    destroy_music(game);
    destroy_clock(game);
    free(game->player);
    sfFont_destroy(game->ui.font);
    sfRenderWindow_destroy(game->game_variable.window);
    free(game);
}
