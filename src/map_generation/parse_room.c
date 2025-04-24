/*
** EPITECH PROJECT, 2024
** parse_room.c
** File description:
** parse_room.c
*/

#include "game.h"

static char *create_room_filename(int room_number)
{
    char *filename = malloc(100 * sizeof(char));

    if (filename == NULL)
        return NULL;
    sprintf(filename, "assets/rooms/room%d", room_number);
    return filename;
}

static int read_room_dimensions(FILE *file, int *width, int *height)
{
    if (fscanf(file, "%d %d", width, height) != 2)
        return 0;
    return 1;
}

static int **allocate_tiles(int height, int width)
{
    int **tiles = malloc(height * sizeof(int *));

    if (tiles == NULL)
        return NULL;
    for (int y = 0; y < height; y++) {
        tiles[y] = malloc(width * sizeof(int));
        if (tiles[y] == NULL) {
            for (int j = 0; j < y; j++)
                free(tiles[j]);
            free(tiles);
            return NULL;
        }
    }
    return tiles;
}

static int read_tiles_data(FILE *file, int **tiles, int height, int width)
{
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (fscanf(file, "%d", &tiles[y][x]) != 1)
                return 0;
            if (tiles[y][x] == 0)
                tiles[y][x] = -1;
        }
    }
    return 1;
}

static void free_tiles(int **tiles, int height)
{
    if (tiles == NULL)
        return;
    for (int y = 0; y < height; y++) {
        if (tiles[y] != NULL)
            free(tiles[y]);
    }
    free(tiles);
}

int is_valid_room_size(int width, int height)
{
    return (width == ROOM_SIZE && height == ROOM_SIZE);
}

FILE *open_room_file(int room_number)
{
    char *filename = create_room_filename(room_number);
    FILE *file = NULL;

    if (filename == NULL)
        return NULL;
    file = fopen(filename, "r");
    free(filename);
    return file;
}

int get_and_validate_dimensions(FILE *file, int *width, int *height)
{
    if (!read_room_dimensions(file, width, height))
        return 0;
    if (!is_valid_room_size(*width, *height))
        return 0;
    return 1;
}

int **prepare_tile_data(FILE *file, int width, int height)
{
    int **tiles = allocate_tiles(height, width);

    if (tiles == NULL)
        return NULL;
    if (!read_tiles_data(file, tiles, height, width)) {
        free_tiles(tiles, height);
        return NULL;
    }
    return tiles;
}

int **parse_room_file_from_path(char *path)
{
    FILE *file;
    int width;
    int height;
    int **tiles = NULL;

    file = fopen(path, "r");
    if (file == NULL)
        return NULL;
    if (!get_and_validate_dimensions(file, &width, &height)) {
        fclose(file);
        return NULL;
    }
    tiles = prepare_tile_data(file, width, height);
    fclose(file);
    return tiles;
}

int **parse_room_file(int i)
{
    FILE *file;
    int width;
    int height;
    int **tiles = NULL;

    file = open_room_file(i);
    if (file == NULL)
        return NULL;
    if (!get_and_validate_dimensions(file, &width, &height)) {
        fclose(file);
        return NULL;
    }
    tiles = prepare_tile_data(file, width, height);
    fclose(file);
    return tiles;
}
