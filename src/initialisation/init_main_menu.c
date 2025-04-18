/*
** EPITECH PROJECT, 2025
** init_main_menu
** File description:
** Main menu initialization for Wolf3D (Backrooms)
*/

#include "game.h"

static void init_title_and_quit(game_t *game, int size)
{
    sfVector2f scale = get_central_pos(game->game_variable.window, size, 0.6f);

    sfText_setCharacterSize(game->ui.main_menu.quit.text, size);
    sfRectangleShape_setPosition(game->ui.main_menu.quit.rect,
        (sfVector2f){scale.x * 2, scale.y});
    sfText_setPosition(game->ui.main_menu.quit.text,
        (sfVector2f){scale.x * 2, scale.y});
    init_text(&game->ui.main_menu.title, "Explore the Backroom",
        game->ui.font);
    sfText_setCharacterSize(game->ui.main_menu.title,
        size_scaled(game->game_variable.window));
    sfText_setPosition(game->ui.main_menu.title,
        get_central_pos(game->game_variable.window, size, 0.1f));
}

static void init_play_button(game_t *game, int size, sfVector2i rect)
{
    sfVector2f scale;

    game->ui.main_menu.play = create_button((sfVector2i){800, 400},
        rect, "Play", game);
    scale = get_central_pos(game->game_variable.window, size, 0.4f);
    sfText_setCharacterSize(game->ui.main_menu.play.text, size);
    sfText_setPosition(game->ui.main_menu.play.text,
        (sfVector2f){scale.x * 2, scale.y});
    sfRectangleShape_setPosition(game->ui.main_menu.play.rect,
        (sfVector2f){scale.x * 2, scale.y});
}

static void init_settings_button(game_t *game, int size, sfVector2i rect)
{
    sfVector2f scale;

    game->ui.main_menu.settings = create_button((sfVector2i){800, 600},
        rect, "Settings", game);
    scale = get_central_pos(game->game_variable.window, size, 0.5f);
    sfText_setCharacterSize(game->ui.main_menu.settings.text, size);
    sfRectangleShape_setPosition(game->ui.main_menu.settings.rect,
        (sfVector2f){scale.x * 2, scale.y});
    sfText_setPosition(game->ui.main_menu.settings.text,
        (sfVector2f){scale.x * 2, scale.y});
}

void init_other_button(game_t *game)
{
    int size = size_scaled(game->game_variable.window) / 2;
    sfVector2i rect = get_size_rect(game->game_variable.window, 230, 60);

    game->ui.main_menu.quit = create_button((sfVector2i){800, 800}, rect,
        "Quit", game);
    init_title_and_quit(game, size);
}

void init_some_button(game_t *game)
{
    int size = size_scaled(game->game_variable.window) / 2;
    sfVector2i rect = get_size_rect(game->game_variable.window, 230, 60);

    init_play_button(game, size, rect);
    init_settings_button(game, size, rect);
}

void init_main_menu(game_t *game)
{
    game->ui.main_menu.selected_option = MAIN_OPTIONS;
    init_settings(game);
    init_settings_ui(game);
    init_texture(&game->ui.main_menu.background_s,
        &game->ui.main_menu.background_t,
        "./assets/textures/background.jpg", game->game_variable.window);
    init_some_button(game);
    init_other_button(game);
}
