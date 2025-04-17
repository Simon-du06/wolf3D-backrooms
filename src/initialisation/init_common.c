/*
** EPITECH PROJECT, 2025
** init_common
** File description:
** Common initialization functions for Wolf3D (Backrooms)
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

/* Changed from static to regular function to be accessible from other files */
void setup_panel(sfRectangleShape **panel, sfVector2u win_size,
    float width_ratio, float height_ratio)
{
    float panel_width = win_size.x * width_ratio;
    float panel_height = win_size.y * height_ratio;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    float panel_y = (win_size.y - panel_height) / 2.0f;

    *panel = sfRectangleShape_create();
    sfRectangleShape_setSize(*panel, (sfVector2f){panel_width, panel_height});
    sfRectangleShape_setFillColor(*panel, sfColor_fromRGBA(50, 50, 50, 220));
    sfRectangleShape_setPosition(*panel, (sfVector2f){panel_x, panel_y});
}

/* Changed from static to regular function to be accessible from other files */
void setup_title(sfText **title, const char *text, sfFont *font,
    sfVector2u win_size, float title_y, unsigned int size_div)
{
    float panel_width = win_size.x * 0.3f;
    float panel_x = (win_size.x - panel_width) / 2.0f;
    unsigned int title_size = win_size.y / size_div;

    init_text(title, text, font);
    sfText_setCharacterSize(*title, title_size);
    sfFloatRect title_bounds = sfText_getLocalBounds(*title);
    float title_x = panel_x + (panel_width - title_bounds.width) / 2.0f
        - title_bounds.left;
    sfText_setPosition(*title, (sfVector2f){title_x, title_y});
}
