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

static void analyse_events(game_t *game)
{
    while (sfRenderWindow_pollEvent(game->window, &game->event)) {
        if (game->event.type == sfEvtClosed)
            close_window(game->window);
    }
    if (sfKeyboard_isKeyPressed(sfKeyEscape))
        close_window(game->window);
}

void display_sprite(game_t *game)
{
    enemy_t *enemy = game->map->enemies;

    while (enemy) {
        // if (enemy->is_active) {
            sfRenderWindow_drawSprite(game->window, enemy->sprite, NULL);
        // }
        enemy = enemy->next;
    }

}

static void render(game_t *game)
{
    sfRenderWindow_clear(game->window, sfBlack);
    draw_floor_and_ceiling(game->window);
    cast_all_rays(game);
    display_minimap(game);
    display_sprite(game);
    sfRenderWindow_display(game->window);
}

int main(int ac, char **av)
{
    game_t *game = init_game();

    if (!game)
        return 84;
    while (sfRenderWindow_isOpen(game->game_variable.window)) {
        analyse_events(game->game_variable.window,
            &game->game_variable.event, game);
        update_player(game, game->player);
        render(game);
    }
    destroy_game(game);
    return 0;
}
