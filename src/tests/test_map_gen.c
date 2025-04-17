#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "game.h"

#define MAP_WIDTH 150
#define MAP_HEIGHT 150

int map[MAP_HEIGHT][MAP_WIDTH];

void generate_maze() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = get_map_material(y, x);
        }
    }
}

// Function to print the maze
void print_maze() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%i", map[y][x]);
        }
        printf("\n");
    }
}

int main() {
    // Generate the maze
    generate_maze();
    
    // Print the maze
    print_maze();
    
    return 0;
}