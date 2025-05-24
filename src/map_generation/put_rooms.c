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

#include <sys/stat.h>
#include <limits.h>

int count_files_in_rooms_folder(void)
{
    DIR *dir = opendir("assets/rooms");
    struct dirent *entry = readdir(dir);
    int count = 0;
    char fullpath[PATH_MAX];
    struct stat st;

    if (!dir)
        return -1;
    while (entry != NULL) {
        if (strncmp(entry->d_name, "room", 4) != 0) {
            entry = readdir(dir);
            continue;
        }
        snprintf(fullpath, sizeof(fullpath), "assets/rooms/%s", entry->d_name);
        if (stat(fullpath, &st) == 0 && S_ISREG(st.st_mode))
            count++;
        entry = readdir(dir);
    }
    closedir(dir);
    return count;
}

int choose_room(room_manager_t *manager, int local_u, int local_v, int random)
{
    int room;
    int material;

    if (!manager || manager->room_count <= 0)
        return 0;
    room = random % (manager->room_count);
    material = get_room_tile(manager, room, local_u, local_v);
    material = material == 0 ? -1 : material;
    return material;
}

int add_room(room_manager_t *manager, float u, float v)
{
    int cell_x = u / ROOM_SIZE;
    int cell_y = v / ROOM_SIZE;
    int local_u = (int) u % ROOM_SIZE;
    int local_v = (int) v % ROOM_SIZE;

    if (local_u < 0)
        local_u = 0;
    if (local_v < 0)
        local_v = 0;
    if (local_u >= ROOM_SIZE)
        local_u = ROOM_SIZE - 1;
    if (local_v >= ROOM_SIZE)
        local_v = ROOM_SIZE - 1;
    srand(cell_x * 200000 + cell_y);
    if (rand() % ROOM_PROBAB == 0) {
        return choose_room(manager, local_u, local_v, rand());
    }
    return 0;
}
