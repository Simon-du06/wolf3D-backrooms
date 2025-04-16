/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

button_t create_button(sfVector2i pos, sfVector2i vector, char *msg,
    game_t *game)
{
    sfRectangleShape *button = sfRectangleShape_create();
    sfText *text = sfText_create();

    sfRectangleShape_setPosition(button, (sfVector2f) {pos.x, pos.y});
    sfRectangleShape_setSize(button, (sfVector2f) {vector.x, vector.y});
    sfRectangleShape_setFillColor(button, sfBlue);
    sfText_setPosition(text, (sfVector2f) {pos.x + 13, pos.y});
    sfText_setString(text, msg);
    sfText_setFont(text, game->ui.font);
    sfText_setColor(text, sfBlack);
    return (button_t) {button, text, sfBlue, NULL, NULL, 0};
}

void init_settings(game_t *game)
{
    game->settings.mouse_sensitivity = 0;
    game->settings.music_volume = 0;
    game->settings.sfx_volume = 0;
    game->ui.main_menu.selected_option = -1;
}

void init_texture(sfSprite **sprite, sfTexture **texture,
    const char *path, sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    sfVector2u tex_size;
    sfVector2f scale;

    *sprite = sfSprite_create();
    *texture = sfTexture_createFromFile(path, NULL);
    tex_size = sfTexture_getSize(*texture);
    scale.x = (float)win_size.x / tex_size.x;
    scale.y = (float)win_size.y / tex_size.y;
    sfSprite_setTexture(*sprite, *texture, sfTrue);
    sfSprite_setScale(*sprite, scale);
}


void init_main_menu(game_t *game)
{
    sfVector2f scale;
    sfVector2i rect = get_size_rect(game->game_variable.window, 230, 60);

    init_settings(game);
    game->ui.font = sfFont_createFromFile("./assets/font/backroom_font.ttf");
    init_texture(&game->ui.main_menu.background_s,
        &game->ui.main_menu.background_t,
        "./assets/textures/background.jpg",
        game->game_variable.window);
    game->ui.main_menu.play = create_button((sfVector2i){800, 400}, rect, "Play", game);
    scale = get_central_pos(game->game_variable.window, size_scaled(game->game_variable.window) / 2, 0.4f);
    sfText_setCharacterSize(game->ui.main_menu.play.text, size_scaled(game->game_variable.window) / 2);
    sfText_setPosition(game->ui.main_menu.play.text, (sfVector2f){scale.x * 2, scale.y});
    sfRectangleShape_setPosition(game->ui.main_menu.play.rect, (sfVector2f){scale.x * 2, scale.y});

    game->ui.main_menu.settings = create_button((sfVector2i){800, 600}, rect, "Settings", game);
    scale = get_central_pos(game->game_variable.window, size_scaled(game->game_variable.window) / 2, 0.5f);
    sfText_setCharacterSize(game->ui.main_menu.settings.text, size_scaled(game->game_variable.window)/ 2);
    sfRectangleShape_setPosition(game->ui.main_menu.settings.rect, (sfVector2f){scale.x * 2, scale.y});
    sfText_setPosition(game->ui.main_menu.settings.text, (sfVector2f){scale.x * 2, scale.y});

    game->ui.main_menu.quit = create_button((sfVector2i){800, 800}, rect, "Quit", game);
    scale = get_central_pos(game->game_variable.window, size_scaled(game->game_variable.window) / 2, 0.6f);
    sfText_setCharacterSize(game->ui.main_menu.quit.text, size_scaled(game->game_variable.window) / 2);
    sfRectangleShape_setPosition(game->ui.main_menu.quit.rect, (sfVector2f){scale.x * 2, scale.y});
    sfText_setPosition(game->ui.main_menu.quit.text, (sfVector2f){scale.x * 2, scale.y});

    init_text(&game->ui.main_menu.title, "Explore the Backroom", game->ui.font);
    sfText_setCharacterSize(game->ui.main_menu.title, size_scaled(game->game_variable.window));
    sfText_setPosition(game->ui.main_menu.title,
        get_central_pos(game->game_variable.window, size_scaled(game->game_variable.window) / 2, 0.1f));
}
