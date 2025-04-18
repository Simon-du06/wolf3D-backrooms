/*
** EPITECH PROJECT, 2025
** main wolf 3D
** File description:
** entry point of wolf 3d
*/

#include "game.h"

void cleanup(sfRenderWindow *window, player_t *player)
{
    free(player);
    sfRenderWindow_destroy(window);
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
    cleanup(game->game_variable.window, game->player);
    destroy_game(game);
    return 0;
}
