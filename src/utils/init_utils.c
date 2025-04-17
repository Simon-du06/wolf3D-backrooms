/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

sfVector2f get_central_pos(sfRenderWindow *window, int size_of_text, float offset)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    float x = (win_size.x - size_of_text) / 4.5f;
    float y = win_size.y * offset;
    return (sfVector2f){x, y};
}

void init_text(sfText **text, const char *string, sfFont *font)
{
    *text = sfText_create();
    sfText_setString(*text, string);
    sfText_setFont(*text, font);
    sfText_setColor(*text, sfWhite);
}

int size_scaled(sfRenderWindow *window)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    int size = win_size.x * 100 / 1920;
    return size;
}

sfVector2i get_size_rect(sfRenderWindow *window, int sizex, int sizey)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    int width = win_size.x * sizex / 1920;
    int height = win_size.y * sizey / 1080;
    return (sfVector2i){width, height};
}

void center_button_rect(sfRenderWindow *window, button_t *button, float y)
{
    sfVector2u win_size = sfRenderWindow_getSize(window);
    sfFloatRect text_bounds = sfText_getLocalBounds(button->text);

    // Largeur et hauteur du rectangle (ajuste les ratios si besoin)
    float rect_width = text_bounds.width * 1.5f + 40;
    float rect_height = text_bounds.height * 2.0f + 20;

    // Centrage horizontal parfait
    float x = (win_size.x - rect_width) / 2.0f;

    sfRectangleShape_setSize(button->rect, (sfVector2f){rect_width, rect_height});
    sfRectangleShape_setPosition(button->rect, (sfVector2f){x, y});

    // Centrage du texte dans le rectangle
    float text_x = x + (rect_width - text_bounds.width) / 2.0f - text_bounds.left;
    float text_y = y + (rect_height - text_bounds.height) / 2.0f - text_bounds.top;
    sfText_setPosition(button->text, (sfVector2f){text_x, text_y});
}
