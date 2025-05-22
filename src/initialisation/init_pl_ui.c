/*
** EPITECH PROJECT, 2025
** init_sensitivity
** File description:
** Sensitivity control initialization for Wolf3D (Backrooms)
*/

#include "game.h"

void init_healthbar(game_t *game, int bar_height,
    int bar_width, sfVector2f pos)
{
    sfVector2u tex_size;

    game->ui.pl_ui.healbar = sfTexture_createFromFile(
        "./assets/textures/heal.png", NULL);
    game->ui.pl_ui.healbar_sprite = sfSprite_create();
    game->ui.pl_ui.rect_heal = sfRectangleShape_create();
    sfRectangleShape_setSize(game->ui.pl_ui.rect_heal,
        (sfVector2f){bar_width, bar_height});
    sfRectangleShape_setFillColor(game->ui.pl_ui.rect_heal,
        sfColor_fromRGBA(0, 255, 0, 255));
    sfRectangleShape_setPosition(game->ui.pl_ui.rect_heal, pos);
    sfSprite_setTexture(game->ui.pl_ui.healbar_sprite,
        game->ui.pl_ui.healbar, sfTrue);
    game->ui.pl_ui.og_size = (sfVector2f){bar_width, bar_height};
    tex_size = sfTexture_getSize(game->ui.pl_ui.healbar);
    sfSprite_setScale(game->ui.pl_ui.healbar_sprite,
        (sfVector2f){
            ((float)bar_width / (float)tex_size.x),
            ((float)bar_height / (float)tex_size.y)});
    sfSprite_setPosition(game->ui.pl_ui.healbar_sprite, pos);
}

void init_pl_ui(game_t *game)
{
    sfVector2u window_size = game->game_variable.size_window;
    float bar_width = window_size.x * 0.3f;
    float bar_height = window_size.y * 0.05f;
    sfVector2f pos = {window_size.x - bar_width - window_size.x * 0.02f,
        window_size.y - bar_height - window_size.y * 0.08f};

    init_healthbar(game, bar_height, bar_width, pos);
    game->ui.pl_ui.timer = sfText_create();
    sfText_setFont(game->ui.pl_ui.timer, game->ui.font);
    create_knife(game);
    create_gun(game);
}
