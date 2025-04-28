/*
** EPITECH PROJECT, 2025
** minimap
** File description:
** display minimap
*/

#include "game.h"

void append_minmap_wall(sfVertexArray *mini_map, game_t *game,
    int i, int j)
{
    sfVector2f offset;
    sfVertex vertexi;
    int view_range = pow(2, VIEW_RANGE);
    player_t *player = game->player;

    offset.x = (i - (MINIMAP_SIZE / 2.0)) * ((2 * view_range) / MINIMAP_SIZE);
    offset.y = (j - (MINIMAP_SIZE / 2.0)) * ((2 * view_range) / MINIMAP_SIZE);
    vertexi.position = (sfVector2f){i, j};
    if (is_wall(game->room_manager,
    player->x + offset.x, player->y + offset.y, game))
        vertexi.color = sfWhite;
    else
        vertexi.color = sfColor_fromRGBA(50, 50, 50, 150);
    sfVertexArray_append(mini_map, vertexi);
}

void draw_player(sfRenderWindow *window, player_t *player)
{
    sfCircleShape *dot = sfCircleShape_create();
    float size = 5;
    sfVector2f pos = (sfVector2f) {MINIMAP_SIZE / 2, MINIMAP_SIZE / 2};
    sfVertex line[2];

    line[0].position = pos;
    line[0].color = sfRed;
    line[1].position = (sfVector2f) {pos.x + cos(player->angle) * 25,
        pos.y + sin(player->angle) * 25};
    line[1].color = sfRed;
    sfCircleShape_setPosition(dot, (sfVector2f) {pos.x - size, pos.y - size});
    sfCircleShape_setRadius(dot, size);
    sfCircleShape_setFillColor(dot, sfRed);
    sfRenderWindow_drawCircleShape(window, dot, NULL);
    sfRenderWindow_drawPrimitives(window, line, 2, sfLines, NULL);
    sfCircleShape_destroy(dot);
}

void display_minimap(game_t *game)
{
    sfVertexArray *mini_map = sfVertexArray_create();

    sfVertexArray_setPrimitiveType(mini_map, sfPoints);
    for (int i = 0; i <= MINIMAP_SIZE; i++) {
        for (int j = 0; j <= MINIMAP_SIZE; j++) {
            append_minmap_wall(mini_map, game, i, j);
        }
    }
    sfRenderWindow_drawVertexArray(game->game_variable.window, mini_map, NULL);
    draw_player(game->game_variable.window, game->player);
    sfVertexArray_destroy(mini_map);
}
