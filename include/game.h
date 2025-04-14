/*
** EPITECH PROJECT, 2025
** include
** File description:
** structure and prototypes for wolf3d
*/


#ifndef _WOLF_
    #define _WOLF_

    #include <SFML/Graphics/RenderWindow.h>
    #include <SFML/Graphics.h>
    #include <SFML/Window/Keyboard.h>
    #include <SFML/Audio.h>
    #include <SFML/Graphics/Export.h>
    #include <SFML/Graphics/Color.h>
    #include <SFML/Graphics/Transform.h>
    #include <SFML/Graphics/Types.h>
    #include <SFML/System/Vector2.h>
    #include <math.h>
    #include <stdbool.h>
    #include <stdlib.h>

typedef struct {
    float x;
    float y;
    float angle;
} player_t;

#define WINDOW_Y = 800
#define WINDOW_X = 600
#define TILE_SIZE 64
#define MAP_WIDTH 20
#define MAP_HEIGHT 15

extern int map[MAP_HEIGHT][MAP_WIDTH];

void init_player(player_t *player);                  // Initializes the player 's position and angle
int is_wall(int x, int y);                           // Returns 1 if the position corresponds to a wall
void draw_floor_and_ceiling(sfRenderWindow *window); // Draws the floor and ceiling of the screen

#endif /* _WOLF_ */
