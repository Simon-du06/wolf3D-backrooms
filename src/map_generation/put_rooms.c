/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"
#include <math.h>
#include <dirent.h>
#include <string.h>

int count_files_in_rooms_folder(void)
{
    DIR *dir;
    struct dirent *entry;
    int count = 0;

    dir = opendir("assets/rooms");
    if (dir == NULL)
        return -1;
    entry = readdir(dir);
    while (entry != NULL) {
        if (strcmp(entry->d_name, ".") != 0 &&
            strcmp(entry->d_name, "..") != 0)
            count++;
        entry = readdir(dir);
    }
    closedir(dir);
    return count;
}

int choose_room(room_manager_t *manager, int local_u, int local_v, int random)
{
    int room;

    if (!manager || manager->room_count <= 0)
        return 0;
    room = random % manager->room_count;
    return get_room_tile(manager, room, local_u, local_v);
}

int add_room(room_manager_t *manager, float u, float v)
{
    int cell_x = u / ROOM_SIZE;
    int cell_y = v / ROOM_SIZE;
    int local_u = (int) u % ROOM_SIZE;
    int local_v = (int) v % ROOM_SIZE;

    srand(cell_x * 2000 + cell_y);
    if (rand() % ROOM_PROBAB == 0) {
        return choose_room(manager, local_u, local_v, rand());
    }
    return 0;
}
