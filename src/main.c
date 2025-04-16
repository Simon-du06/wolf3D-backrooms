/*
** EPITECH PROJECT, 2025
** main wolf 3D
** File description:
** entry point of wolf 3d
*/

#include "game.h"

static void close_window(sfRenderWindow *window)
{
    sfRenderWindow_close(window);
}

static void analyse_events(sfRenderWindow *window, sfEvent *event)
{
    while (sfRenderWindow_pollEvent(window, event)) {
        if (event->type == sfEvtClosed)
            close_window(window);
    }
    if (sfKeyboard_isKeyPressed(sfKeyEscape))
        close_window(window);
}

sfRenderWindow *init_window(unsigned int width,
    unsigned int height, const char *title)
{
    sfRenderWindow *window;
    sfVideoMode video_mode = (sfVideoMode) {width, height, 32};

    window = sfRenderWindow_create(video_mode, title, sfDefaultStyle, NULL);
    sfRenderWindow_setFramerateLimit(window, 60);
    return window;
}

void cleanup(sfRenderWindow *window, player_t *player)
{
    free(player);
    sfRenderWindow_destroy(window);
}

void render(sfRenderWindow *window, player_t *player)
{
    sfRenderWindow_clear(window, sfBlack);
    draw_floor_and_ceiling(window);
    cast_all_rays(window, player);
    sfRenderWindow_display(window);
}

int main(int ac, char **av)
{
    sfRenderWindow *window = init_window(WINDOW_X, WINDOW_Y, "wolf3d");
    sfEvent event;
    game_t *game = malloc(sizeof(game_t));
    player_t *player = malloc(sizeof(player_t));

    if (!player)
        return 84;
    init_player(player);
    while (sfRenderWindow_isOpen(window)) {
        analyse_events(window, &event);
        narration(game);
        update_player(player);
        render(window, player);
    }
    cleanup(window, player);
    return 0;
}
