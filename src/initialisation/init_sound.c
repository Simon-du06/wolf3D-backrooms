/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

void init_sound(game_t *game)
{
    game->sound_effects.click =
        sfMusic_createFromFile("./assets/sound_effect/click.mp3");
    game->sound_effects.main_music =
        sfMusic_createFromFile(
        "./assets/music/it's_just_a_burning_memory.mp3");
    game->sound_effects.elevator =
        sfMusic_createFromFile("./assets/sound_effect/elevator.mp3");
    game->sound_effects.hotel_room =
        sfMusic_createFromFile("./assets/music/hotel.mp3");
    game->sound_effects.pool_room =
    sfMusic_createFromFile("./assets/music/poolroom.mp3");
    game->sound_effects.gunshot =
    sfMusic_createFromFile("./assets/sound_effect/shot.mp3");
    game->sound_effects.buzzing =
    sfMusic_createFromFile("./assets/sound_effect/buzzing.mp3");
    game->sound_effects.reload =
    sfMusic_createFromFile("./assets/sound_effect/reload.mp3");
    game->sound_effects.empty =
    sfMusic_createFromFile("./assets/sound_effect/empty_gun.mp3");
}

void init_sfx(game_t *game, panel_info_t *panel_info)
{
    volume_ui_t *vol_ui = &game->ui.volume_ui;
    sfFloatRect sfx_label_bounds;
    float sfx_btn_y;
    float btn_height = (*panel_info).height * 0.16f;
    float btn_y = (*panel_info).title_y + (*panel_info).title_size
    + (*panel_info).height * 0.05f;
    float val_y = btn_y + btn_height * 0.1f;
    float sfx_label_y = val_y + btn_height + (*panel_info).height * 0.04f;

    init_sfx_label(vol_ui, panel_info, sfx_label_y, &sfx_label_bounds);
    sfx_btn_y = sfx_label_y + sfx_label_bounds.height +
    (*panel_info).height * 0.06f;
    init_volume_sfx_controls(vol_ui, game, panel_info, sfx_btn_y);
    init_volume_sfx_value(vol_ui, panel_info, sfx_btn_y);
}

void init_ui(game_t *game)
{
    init_main_menu(game);
    init_pause_menu(game);
    init_resolution_menu(game);
    init_volume_menu(game);
    init_sensitivity_menu(game);
    init_inventory_menu(game);
    game->transition.rect = sfRectangleShape_create();
    sfRectangleShape_setSize(game->transition.rect, (sfVector2f){
        game->game_variable.size_window.x, game->game_variable.size_window.y});
    init_pl_ui(game);
}
