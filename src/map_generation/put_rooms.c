/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"
#include <math.h>

int add_room(int u, int v)
{
    int cell_x = u / ROOM_SIZE;
    int cell_y = v / ROOM_SIZE;
    int local_u = u % ROOM_SIZE;
    int local_v = v % ROOM_SIZE;
    
    srand(cell_x * 2000 + cell_y);
    if (rand() % ROOM_PROBAB == 0) {
        if (local_u == 0 || local_u == ROOM_SIZE - 1 || 
            local_v == 0 || local_v == ROOM_SIZE - 1) {
            return -1;
        }
        return 2;
    }
    return 0;
}
