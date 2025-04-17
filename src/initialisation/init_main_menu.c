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
    game->settings.mouse_sensitivity = 1;
    game->settings.music_volume = 100;
    game->settings.sfx_volume = 100;
    game->ui.settings_ui.selected_option = SETTINGS_IN;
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

static void init_resolution_panel(resolution_ui_t *res_ui, sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.3f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;

    res_ui->panel = sfRectangleShape_create();
    sfRectangleShape_setSize(res_ui->panel, 
        (sfVector2f){panel_width, panel_height});
    sfRectangleShape_setFillColor(res_ui->panel, 
        sfColor_fromRGBA(50, 50, 50, 220));
    sfRectangleShape_setPosition(res_ui->panel, 
        (sfVector2f){panel_x, panel_y});
}

static void init_resolution_title(resolution_ui_t *res_ui,
    sfFont *font, sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.3f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;
    
    init_text(&res_ui->title, "Resolution", font);
    unsigned int title_size = win_size.y / 22;
    sfText_setCharacterSize(res_ui->title, title_size);
    sfFloatRect title_bounds = sfText_getLocalBounds(res_ui->title);
    float title_x = panel_x + (panel_width - title_bounds.width) / 2.0f 
        - title_bounds.left;
    float title_y = panel_y + panel_height * 0.08f;
    sfText_setPosition(res_ui->title, (sfVector2f){title_x, title_y});
}

static void init_resolution_buttons(resolution_ui_t *res_ui,
    game_t *game, float title_y, unsigned int title_size)
{
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.3f;
    float btn_height = panel_height * 0.18f;
    float space = btn_height + panel_height * 0.06f;
    float first_btn_y = title_y + title_size + panel_height * 0.08f;

    res_ui->res_1920 = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "1920x1080", game);
    sfText_setCharacterSize(res_ui->res_1920.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &res_ui->res_1920, first_btn_y);

    res_ui->res_800 = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "800x600", game);
    sfText_setCharacterSize(res_ui->res_800.text, btn_height * 0.5f);
    center_button_rect(game->game_variable.window, &res_ui->res_800, 
        first_btn_y + space);
}

void init_resolution_menu(game_t *game)
{
    resolution_ui_t *res_ui = &game->ui.resolution_ui;
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);
    float panel_height = win_size.y * 0.3f;
    float panel_y = (win_size.y - panel_height) / 2.0f;
    
    init_resolution_panel(res_ui, game->game_variable.window);
    init_resolution_title(res_ui, game->ui.font, game->game_variable.window);
    
    unsigned int title_size = win_size.y / 22;
    float title_y = panel_y + panel_height * 0.08f;
    init_resolution_buttons(res_ui, game, title_y, title_size);
}

static void init_volume_panel(volume_ui_t *vol_ui, sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.38f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;

    vol_ui->panel = sfRectangleShape_create();
    sfRectangleShape_setSize(vol_ui->panel, 
        (sfVector2f){panel_width, panel_height});
    sfRectangleShape_setFillColor(vol_ui->panel, 
        sfColor_fromRGBA(50, 50, 50, 220));
    sfRectangleShape_setPosition(vol_ui->panel, 
        (sfVector2f){panel_x, panel_y});
}

static void init_volume_title(volume_ui_t *vol_ui, sfFont *font,
    sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.38f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;

    init_text(&vol_ui->title, "Volume", font);
    unsigned int title_size = win_size.y / 24;
    sfText_setCharacterSize(vol_ui->title, title_size);
    sfFloatRect title_bounds = sfText_getLocalBounds(vol_ui->title);
    float title_x = panel_x + (panel_width - title_bounds.width) / 2.0f 
        - title_bounds.left;
    float title_y = panel_y + panel_height * 0.07f;
    sfText_setPosition(vol_ui->title, (sfVector2f){title_x, title_y});
}

static void init_volume_music_buttons(volume_ui_t *vol_ui, game_t *game,
    float panel_x, float panel_width, float panel_height, float title_y,
    unsigned int title_size)
{
    float btn_width = panel_width * 0.18f;
    float btn_height = panel_height * 0.16f;
    float btn_y = title_y + title_size + panel_height * 0.05f;
    float btn_minus_x = panel_x + panel_width * 0.18f;
    float btn_plus_x = panel_x + panel_width * 0.64f;

    vol_ui->minus = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "-", game);
    sfRectangleShape_setSize(vol_ui->minus.rect, 
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->minus.rect, 
        (sfVector2f){btn_minus_x, btn_y});
    sfText_setCharacterSize(vol_ui->minus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->minus.text, 
        (sfVector2f){btn_minus_x + btn_width/4, btn_y});

    vol_ui->plus = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "+", game);
    sfRectangleShape_setSize(vol_ui->plus.rect, 
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->plus.rect, 
        (sfVector2f){btn_plus_x, btn_y});
    sfText_setCharacterSize(vol_ui->plus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->plus.text, 
        (sfVector2f){btn_plus_x + btn_width/4, btn_y});
}

static void init_volume_music_value(volume_ui_t *vol_ui, sfFont *font,
    float panel_x, float panel_width, float btn_height, float btn_y)
{
    init_text(&vol_ui->value_text, "100", font);
    sfText_setCharacterSize(vol_ui->value_text, btn_height * 0.7f);
    sfFloatRect val_bounds = sfText_getLocalBounds(vol_ui->value_text);
    float val_x = panel_x + (panel_width - val_bounds.width) / 2.0f 
        - val_bounds.left;
    float val_y = btn_y + btn_height * 0.1f;
    sfText_setPosition(vol_ui->value_text, (sfVector2f){val_x, val_y});
}

static void init_volume_sfx_label(volume_ui_t *vol_ui, sfFont *font,
    float panel_x, float panel_width, float panel_height, float btn_height,
    float val_y)
{
    init_text(&vol_ui->sfx_label, "Volume SFX", font);
    sfText_setCharacterSize(vol_ui->sfx_label, btn_height * 0.7f);
    sfFloatRect sfx_label_bounds = sfText_getLocalBounds(vol_ui->sfx_label);
    float sfx_label_x = panel_x + (panel_width - sfx_label_bounds.width) / 2.0f 
        - sfx_label_bounds.left;
    float sfx_label_y = val_y + btn_height + panel_height * 0.04f;
    sfText_setPosition(vol_ui->sfx_label, 
        (sfVector2f){sfx_label_x, sfx_label_y});
}

static void init_volume_sfx_buttons(volume_ui_t *vol_ui, game_t *game,
    float panel_x, float panel_width, float panel_height, float btn_height,
    float sfx_label_y, sfFloatRect sfx_label_bounds)
{
    float btn_width = panel_width * 0.18f;
    float sfx_btn_y = sfx_label_y + sfx_label_bounds.height 
        + panel_height * 0.06f;
    float btn_minus_x = panel_x + panel_width * 0.18f;
    float btn_plus_x = panel_x + panel_width * 0.64f;

    vol_ui->sfx_minus = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "-", game);
    sfRectangleShape_setSize(vol_ui->sfx_minus.rect, 
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->sfx_minus.rect, 
        (sfVector2f){btn_minus_x, sfx_btn_y});
    sfText_setCharacterSize(vol_ui->sfx_minus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->sfx_minus.text, 
        (sfVector2f){btn_minus_x + btn_width/4, sfx_btn_y});

    vol_ui->sfx_plus = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "+", game);
    sfRectangleShape_setSize(vol_ui->sfx_plus.rect, 
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(vol_ui->sfx_plus.rect, 
        (sfVector2f){btn_plus_x, sfx_btn_y});
    sfText_setCharacterSize(vol_ui->sfx_plus.text, btn_height * 0.7f);
    sfText_setPosition(vol_ui->sfx_plus.text, 
        (sfVector2f){btn_plus_x + btn_width/4, sfx_btn_y});
}

static void init_volume_sfx_value(volume_ui_t *vol_ui, sfFont *font,
    float panel_x, float panel_width, float panel_height, float btn_height,
    float sfx_label_y, sfFloatRect sfx_label_bounds)
{
    float sfx_btn_y = sfx_label_y + sfx_label_bounds.height 
        + panel_height * 0.06f;
    
    init_text(&vol_ui->sfx_value_text, "100", font);
    sfText_setCharacterSize(vol_ui->sfx_value_text, btn_height * 0.7f);
    sfFloatRect sfx_val_bounds = sfText_getLocalBounds(vol_ui->sfx_value_text);
    float sfx_val_x = panel_x + (panel_width - sfx_val_bounds.width) / 2.0f 
        - sfx_val_bounds.left;
    float sfx_val_y = sfx_btn_y + btn_height * 0.1f;
    sfText_setPosition(vol_ui->sfx_value_text, 
        (sfVector2f){sfx_val_x, sfx_val_y});
}

void init_volume_menu(game_t *game)
{
    volume_ui_t *vol_ui = &game->ui.volume_ui;
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.38f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;
    float btn_height = panel_height * 0.16f;
    
    init_volume_panel(vol_ui, game->game_variable.window);
    init_volume_title(vol_ui, game->ui.font, game->game_variable.window);
    
    unsigned int title_size = win_size.y / 24;
    float title_y = panel_y + panel_height * 0.07f;
    init_volume_music_buttons(vol_ui, game, panel_x, panel_width, 
        panel_height, title_y, title_size);
    
    float btn_y = title_y + title_size + panel_height * 0.05f;
    init_volume_music_value(vol_ui, game->ui.font, panel_x, 
        panel_width, btn_height, btn_y);

    float val_y = btn_y + btn_height * 0.1f;
    init_volume_sfx_label(vol_ui, game->ui.font, panel_x, panel_width, 
        panel_height, btn_height, val_y);
    
    sfFloatRect sfx_label_bounds = sfText_getLocalBounds(vol_ui->sfx_label);
    float sfx_label_y = val_y + btn_height + panel_height * 0.04f;
    init_volume_sfx_buttons(vol_ui, game, panel_x, panel_width, panel_height, 
        btn_height, sfx_label_y, sfx_label_bounds);
    init_volume_sfx_value(vol_ui, game->ui.font, panel_x, panel_width, 
        panel_height, btn_height, sfx_label_y, sfx_label_bounds);
}

static void init_sensitivity_panel(sensitivity_ui_t *sens_ui, 
    sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.25f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;

    sens_ui->panel = sfRectangleShape_create();
    sfRectangleShape_setSize(sens_ui->panel, 
        (sfVector2f){panel_width, panel_height});
    sfRectangleShape_setFillColor(sens_ui->panel, 
        sfColor_fromRGBA(50, 50, 50, 220));
    sfRectangleShape_setPosition(sens_ui->panel, 
        (sfVector2f){panel_x, panel_y});
}

static void init_sensitivity_title(sensitivity_ui_t *sens_ui, sfFont *font,
    sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.25f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;
    
    init_text(&sens_ui->title, "Sensitivity", font);
    unsigned int title_size = win_size.y / 24;
    sfText_setCharacterSize(sens_ui->title, title_size);
    sfFloatRect title_bounds = sfText_getLocalBounds(sens_ui->title);
    float title_x = panel_x + (panel_width - title_bounds.width) / 2.0f 
        - title_bounds.left;
    float title_y = panel_y + panel_height * 0.10f;
    sfText_setPosition(sens_ui->title, (sfVector2f){title_x, title_y});
}

static void init_sensitivity_buttons(sensitivity_ui_t *sens_ui, game_t *game,
    float panel_x, float panel_width, float panel_height, float title_y,
    unsigned int title_size)
{
    float btn_width = panel_width * 0.18f;
    float btn_height = panel_height * 0.32f;
    float btn_y = title_y + title_size + panel_height * 0.08f;
    float btn_minus_x = panel_x + panel_width * 0.18f;
    float btn_plus_x = panel_x + panel_width * 0.64f;

    sens_ui->minus = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "-", game);
    sfRectangleShape_setSize(sens_ui->minus.rect, 
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(sens_ui->minus.rect, 
        (sfVector2f){btn_minus_x, btn_y});
    sfText_setCharacterSize(sens_ui->minus.text, btn_height * 0.7f);
    sfText_setPosition(sens_ui->minus.text, 
        (sfVector2f){btn_minus_x + btn_width/4, btn_y});

    sens_ui->plus = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "+", game);
    sfRectangleShape_setSize(sens_ui->plus.rect, 
        (sfVector2f){btn_width, btn_height});
    sfRectangleShape_setPosition(sens_ui->plus.rect, 
        (sfVector2f){btn_plus_x, btn_y});
    sfText_setCharacterSize(sens_ui->plus.text, btn_height * 0.7f);
    sfText_setPosition(sens_ui->plus.text, 
        (sfVector2f){btn_plus_x + btn_width/4, btn_y});
}

static void init_sensitivity_value(sensitivity_ui_t *sens_ui, sfFont *font,
    float panel_x, float panel_width, float panel_height, float title_y,
    unsigned int title_size)
{
    float btn_height = panel_height * 0.32f;
    float btn_y = title_y + title_size + panel_height * 0.08f;
    
    init_text(&sens_ui->value_text, "1.0", font);
    sfText_setCharacterSize(sens_ui->value_text, btn_height * 0.7f);
    sfFloatRect val_bounds = sfText_getLocalBounds(sens_ui->value_text);
    float val_x = panel_x + (panel_width - val_bounds.width) / 2.0f 
        - val_bounds.left;
    float val_y = btn_y + btn_height * 0.1f;
    sfText_setPosition(sens_ui->value_text, (sfVector2f){val_x, val_y});
}

void init_sensitivity_menu(game_t *game)
{
    sensitivity_ui_t *sens_ui = &game->ui.sensitivity_ui;
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);
    float panel_width = win_size.x * 0.3f;
    float panel_height = win_size.y * 0.25f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;

    init_sensitivity_panel(sens_ui, game->game_variable.window);
    init_sensitivity_title(sens_ui, game->ui.font, game->game_variable.window);
    
    unsigned int title_size = win_size.y / 24;
    float title_y = panel_y + panel_height * 0.10f;
    init_sensitivity_buttons(sens_ui, game, panel_x, panel_width, 
        panel_height, title_y, title_size);
    init_sensitivity_value(sens_ui, game->ui.font, panel_x, panel_width, 
        panel_height, title_y, title_size);
}

static void init_settings_panel(settings_ui_t *set_ui, sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    float panel_width = win_size.x * 0.4f;
    float panel_height = win_size.y * 0.6f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;

    set_ui->panel = sfRectangleShape_create();
    sfRectangleShape_setSize(set_ui->panel, 
        (sfVector2f){panel_width, panel_height});
    sfRectangleShape_setFillColor(set_ui->panel, 
        sfColor_fromRGBA(50, 50, 50, 220));
    sfRectangleShape_setPosition(set_ui->panel, 
        (sfVector2f){panel_x, panel_y});
}

static void init_settings_title(settings_ui_t *set_ui, sfFont *font,
    sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    float panel_width = win_size.x * 0.4f;
    float panel_height = win_size.y * 0.6f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;
    
    init_text(&set_ui->title, "Settings", font);
    unsigned int title_size = win_size.y / 18;
    sfText_setCharacterSize(set_ui->title, title_size);
    sfFloatRect title_bounds = sfText_getLocalBounds(set_ui->title);
    float title_x = panel_x + (panel_width - title_bounds.width) / 2.0f 
        - title_bounds.left;
    float title_y = panel_y + panel_height * 0.08f;
    sfText_setPosition(set_ui->title, (sfVector2f){title_x, title_y});
}

static void init_settings_buttons(settings_ui_t *set_ui, game_t *game,
    float title_y, unsigned int title_size, float panel_height)
{
    float space = panel_height * 0.12f + panel_height * 0.04f;
    float first_btn_y = title_y + title_size + panel_height * 0.08f;

    set_ui->volume = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "Volume", game);
    sfText_setCharacterSize(set_ui->volume.text, panel_height * 0.12f * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->volume, first_btn_y);

    set_ui->sensitivity = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "Sensitivity", game);
    sfText_setCharacterSize(set_ui->sensitivity.text, 
        panel_height * 0.12f * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->sensitivity, 
        first_btn_y + space);

    set_ui->resolution = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "Fullscreen", game);
    sfText_setCharacterSize(set_ui->resolution.text, 
        panel_height * 0.12f * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->resolution, 
        first_btn_y + 2 * space);

    set_ui->back = create_button((sfVector2i){0, 0}, 
        (sfVector2i){0, 0}, "Back", game);
    sfText_setCharacterSize(set_ui->back.text, panel_height * 0.12f * 0.5f);
    center_button_rect(game->game_variable.window, &set_ui->back, 
        first_btn_y + 3 * space);
}

void init_settings_ui(game_t *game)
{
    settings_ui_t *set_ui = &game->ui.settings_ui;
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);
    float panel_height = win_size.y * 0.6f;
    float panel_y = (win_size.y - panel_height) / 2.0f;

    init_settings_panel(set_ui, game->game_variable.window);
    init_settings_title(set_ui, game->ui.font, game->game_variable.window);
    
    unsigned int title_size = win_size.y / 18;
    float title_y = panel_y + panel_height * 0.08f;
    init_settings_buttons(set_ui, game, title_y, title_size, panel_height);
}

static void init_other_button(game_t *game)
{
    int size = size_scaled(game->game_variable.window) / 2;
    sfVector2f scale;
    sfVector2i rect = get_size_rect(game->game_variable.window, 230, 60);
 
    game->ui.main_menu.quit = create_button((sfVector2i){800, 800}, rect,
        "Quit", game);
    scale = get_central_pos(game->game_variable.window, size, 0.6f);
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

static void init_some_button(game_t *game)
{
    sfVector2f scale;
    int size = size_scaled(game->game_variable.window) / 2;
    sfVector2i rect = get_size_rect(game->game_variable.window, 230, 60);
 
    game->ui.main_menu.play = create_button((sfVector2i){800, 400},
        rect, "Play", game);
    scale = get_central_pos(game->game_variable.window, size, 0.4f);
    sfText_setCharacterSize(game->ui.main_menu.play.text, size);
    sfText_setPosition(game->ui.main_menu.play.text,
        (sfVector2f){scale.x * 2, scale.y});
    sfRectangleShape_setPosition(game->ui.main_menu.play.rect,
        (sfVector2f){scale.x * 2, scale.y});
    game->ui.main_menu.settings = create_button((sfVector2i){800, 600},
        rect, "Settings", game);
    scale = get_central_pos(game->game_variable.window, size, 0.5f);
    sfText_setCharacterSize(game->ui.main_menu.settings.text, size);
    sfRectangleShape_setPosition(game->ui.main_menu.settings.rect,
        (sfVector2f){scale.x * 2, scale.y});
    sfText_setPosition(game->ui.main_menu.settings.text,
        (sfVector2f){scale.x * 2, scale.y});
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
