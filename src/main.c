/*
** EPITECH PROJECT, 2025
** main wolf 3D
** File description:
** entry point of wolf 3d
*/

#include "game.h"

int main(int ac, char **av)
{
    game_t *game = init_game();

    srand(time(NULL));
    if (!game)
        return 84;
    fflush(stdin);
    while (sfRenderWindow_isOpen(game->game_variable.window)) {
        analyse_events(game->game_variable.window,
            &game->game_variable.event, game);
        move_all_enemies(game);
        update_player(game, game->player);
        render(game);
    }
    save(game);
    destroy_game(game);
    return 0;
}
