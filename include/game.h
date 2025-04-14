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

    #define WINDOW_Y 600
    #define WINDOW_X 800
    #define TILE_SIZE 64
    #define MAP_WIDTH 20
    #define MAP_HEIGHT 15

typedef struct {
    float x;
    float y;
    float angle;
} player_t;

extern int map[MAP_HEIGHT][MAP_WIDTH];

void init_player(player_t *player);
int is_wall(int x, int y);
void draw_floor_and_ceiling(sfRenderWindow *window);

#endif /* _WOLF_ */
