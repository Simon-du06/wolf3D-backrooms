/*
** EPITECH PROJECT, 2025
** room_manager.c
** File description:
** manages room layouts for efficient access
*/

#include "game.h"

room_manager_t *create_room_manager(void)
{
    room_manager_t *manager = malloc(sizeof(room_manager_t));

    if (!manager)
        return NULL;
    manager->room_layouts = NULL;
    manager->room_count = 0;
    return manager;
}

int load_special_rooms(room_manager_t *manager)
{
    manager->elevator = parse_room_file_from_path("assets/rooms/special/elevator");
    if (!manager->elevator) {
        return 0;
    }
    manager->spawn = parse_room_file_from_path("assets/rooms/special/spawn");
    if (!manager->spawn) {
        free_room_layout(manager->elevator);
        return 0;
    }
    return 1;
}

int load_all_rooms(room_manager_t *manager)
{
    int count = count_files_in_rooms_folder();

    if (count <= 0 || !manager)
        return 0;
    manager->room_count = count;
    manager->room_layouts = malloc(count * sizeof(int **));
    if (!manager->room_layouts)
        return 0;
    for (int i = 0; i < count; i++) {
        manager->room_layouts[i] = parse_room_file(i);
        if (!manager->room_layouts[i]) {
            for (int j = 0; j < i; j++) {
                free_room_layout(manager->room_layouts[j]);
            }
            free(manager->room_layouts);
            manager->room_layouts = NULL;
            return 0;
        }
    }
    return load_special_rooms(manager);
}

void free_room_layout(int **layout)
{
    if (!layout)
        return;
    for (int y = 0; y < ROOM_SIZE; y++) {
        if (layout[y])
            free(layout[y]);
    }
    free(layout);
}

void destroy_room_manager(room_manager_t *manager)
{
    if (!manager)
        return;
    if (manager->room_layouts) {
        for (int i = 0; i < manager->room_count; i++) {
            free_room_layout(manager->room_layouts[i]);
        }
    }
    free(manager);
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
