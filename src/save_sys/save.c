/*
** EPITECH PROJECT, 2025
** is_event_finished
** File description:
** check if the event is finished
*/

#include "game.h"

static void print_all_inv(FILE *fd, game_t *game)
{
    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++)
    {
        fprintf(fd, "%d", game->ui.inventory_ui.ui_items[i].id);
        if (i != MAX_INVENTORY_ITEMS - 1) {
            fprintf(fd, ";");
        }
    }
}

void save(game_t *game)
{
    FILE *fd = fopen("./assets/save/backroom.save", "w");

    if (!fd) {
        return;
    }
    fprintf(fd, "sensitivity;%f\n", game->settings.mouse_sensitivity);
    fprintf(fd, "music;%d\n", (int)game->settings.music_volume);
    fprintf(fd, "sfx;%d\n", (int)game->settings.sfx_volume);
    fprintf(fd, "health;%d\n", game->game_variable.health);
    fprintf(fd, "stamina;%d\n", game->game_variable.stamina);
    fprintf(fd, "sanity;%d\n", game->game_variable.sanity);
    fprintf(fd, "px;%d\n", (int)game->player->x);
    fprintf(fd, "py;%d\n", (int)game->player->y);
    fprintf(fd, "angle;%g\n", game->player->angle);
    fprintf(fd, "chapter;%d\n", game->narrative.chapter);
    fprintf(fd, "inventory;");
    print_all_inv(fd, game);
    fprintf(fd, "\n");
    fprintf(fd, "score;%d\n", game->game_variable.score);
    fclose(fd);
}
