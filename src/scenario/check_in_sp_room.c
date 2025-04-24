/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

static void check_sp_place_r(game_t *game)
{
    /*si le joueur regarde bien le bon block on affiche un message et 
    si il le regarde et qu'il a appuyer sur E, on ouvre l'ascensceur donc :
    crate_msg("open elevator press E"), if press e, create event modifie the x,y block.*/
}

void check_in_sp_room(game_t *game)
{
    switch (game->level)
    {
    case REAL_WORLD:
        check_sp_place_r(game);
        break;
    default:
        break;
    }
}