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

void init_settings_ui(game_t *game)
{
    settings_ui_t *set_ui = &game->ui.settings_ui;
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);

    // Panel centré et responsive
    set_ui->panel = sfRectangleShape_create();
    float panel_width = win_size.x * 0.4f;
    float panel_height = win_size.y * 0.6f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;
    sfRectangleShape_setSize(set_ui->panel, (sfVector2f){panel_width, panel_height});
    sfRectangleShape_setFillColor(set_ui->panel, sfColor_fromRGBA(50, 50, 50, 220));
    sfRectangleShape_setPosition(set_ui->panel, (sfVector2f){panel_x, panel_y});

    // Titre centré en haut du panel
    init_text(&set_ui->title, "Settings", game->ui.font);
    unsigned int title_size = win_size.y / 18;
    sfText_setCharacterSize(set_ui->title, title_size);
    sfFloatRect title_bounds = sfText_getLocalBounds(set_ui->title);
    float title_x = panel_x + (panel_width - title_bounds.width) / 2.0f - title_bounds.left;
    float title_y = panel_y + panel_height * 0.08f;
    sfText_setPosition(set_ui->title, (sfVector2f){title_x, title_y});

    // Boutons (Volume, Sensitivity, Fullscreen, Back)
    float btn_width = panel_width * 0.7f;
    float btn_height = panel_height * 0.12f;
    float btn_x = panel_x + (panel_width - btn_width) / 2.0f;
    float first_btn_y = title_y + title_size + panel_height * 0.08f;
    float space = btn_height + panel_height * 0.04f;

    set_ui->volume = create_button((sfVector2i){0, 0}, (sfVector2i){0, 0}, "Volume", game);
    sfText_setCharacterSize(set_ui->volume.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->volume, first_btn_y);

    set_ui->sensitivity = create_button((sfVector2i){0, 0}, (sfVector2i){0, 0}, "Sensitivity", game);
    sfText_setCharacterSize(set_ui->sensitivity.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->sensitivity, first_btn_y + space);

    set_ui->fullscreen = create_button((sfVector2i){0, 0}, (sfVector2i){0, 0}, "Fullscreen", game);
    sfText_setCharacterSize(set_ui->fullscreen.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->fullscreen, first_btn_y + 2 * space);

    set_ui->back = create_button((sfVector2i){0, 0}, (sfVector2i){0, 0}, "Back", game);
    sfText_setCharacterSize(set_ui->back.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->back, first_btn_y + 3 * space);

    set_ui->is_visible = false;
}

void init_main_menu(game_t *game)
{
    sfVector2f scale;
    sfVector2i rect = get_size_rect(game->game_variable.window, 230, 60);

    game->ui.main_menu.selected_option = MAIN_OPTIONS;
    init_settings(game);
    init_settings_ui(game);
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
