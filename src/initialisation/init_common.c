/*
** EPITECH PROJECT, 2025
** init_common
** File description:
** Common initialization functions for Wolf3D (Backrooms)
*/

#include "game.h"

panel_info_t create_panel_info(game_t *game, sfVector2f ratio,
    const char *title_text, unsigned int size_div)
{
    sfVector2u win_size = sfRenderWindow_getSize(game->game_variable.window);
    panel_info_t info;
    float width_ratio = ratio.x;
    float height_ratio = ratio.y;

    info.win_size = win_size;
    info.width = win_size.x * width_ratio;
    info.height = win_size.y * height_ratio;
    info.x = (win_size.x - info.width) / 2.0f;
    info.y = (win_size.y - info.height) / 2.0f;
    info.title_y = info.y + info.height * 0.10f;
    info.title_size = win_size.y / size_div;
    info.title_text = title_text;
    info.font = game->ui.font;
    return info;
}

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

void setup_panel(sfRectangleShape **panel, panel_info_t *info)
{
    *panel = sfRectangleShape_create();
    sfRectangleShape_setSize(*panel, (sfVector2f){info->width, info->height});
    sfRectangleShape_setFillColor(*panel, sfColor_fromRGBA(50, 50, 50, 220));
    sfRectangleShape_setPosition(*panel, (sfVector2f){info->x, info->y});
}

void setup_title(sfText **title, panel_info_t *info)
{
    sfFloatRect title_bounds;
    float title_x;

    init_text(title, info->title_text, info->font);
    sfText_setCharacterSize(*title, info->title_size);
    title_bounds = sfText_getLocalBounds(*title);
    title_x = info->x + (info->width - title_bounds.width) / 2.0f
        - title_bounds.left;
    sfText_setPosition(*title, (sfVector2f){title_x, info->title_y});
}
