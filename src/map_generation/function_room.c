/*
** EPITECH PROJECT, 2024
** parse_room.c
** File description:
** parse_room.c
*/

#include "game.h"

char *create_room_filename(int room_number)
{
    char *filename = malloc(100 * sizeof(char));

    if (filename == NULL)
        return NULL;
    sprintf(filename, "assets/rooms/room%d", room_number);
    return filename;
}

int get_room_tile(room_manager_t *manager, int room_index, int x, int y)
{
    if (!manager || !manager->room_layouts ||
        room_index < 0 || room_index >= manager->room_count)
        return 0;
    if (!manager->room_layouts[room_index])
        return 0;
    if (x < 0 || x >= ROOM_SIZE || y < 0 || y >= ROOM_SIZE)
        return 0;
    return manager->room_layouts[room_index][y][x];
}
