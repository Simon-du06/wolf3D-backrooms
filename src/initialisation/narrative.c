/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

static void cpy_backroom(game_t *game)
{
    strcpy(game->narrative.current_chapter, "The Backrooms.");
    if (game->narrative.chapter == 1)
        strcpy(game->narrative.objectif, "Inspect the elevator");
    if (game->narrative.chapter == 2)
        strcpy(game->narrative.objectif, "Find the book");
    if (game->narrative.chapter == 3)
        strcpy(game->narrative.objectif, "Get back to the elevator");
    if (game->narrative.chapter == 4)
        strcpy(game->narrative.objectif, "Find the engrenage");
}

void update_obj_label(game_t *game)
{
    if (game->narrative.chapter == 0) {
        strcpy(game->narrative.current_chapter, "THE HOTEL");
        strcpy(game->narrative.objectif, "GO TO THE ELEVATOR");
    }
    if (game->narrative.chapter < 5) {
        cpy_backroom(game);
    }
    if (game->narrative.chapter >= 5) {
        strcpy(game->narrative.current_chapter, "The Pool Rooms.");
        if (game->narrative.chapter == 5) {
            create_all_thung(game);
            strcpy(game->narrative.objectif, "Kill 20 Thung Thung Sahur");
        }
    }
}
