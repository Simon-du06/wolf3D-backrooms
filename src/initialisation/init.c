/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

sfRenderWindow *init_window(unsigned int width,
    unsigned int height, const char *title)
{
    sfRenderWindow *window;
    sfVideoMode video_mode = (sfVideoMode) {width, height, 32};

    window = sfRenderWindow_create(video_mode, title,
        sfResize | sfClose, NULL);
    sfRenderWindow_setFramerateLimit(window, 60);
    return window;
}

void init_ui(game_t *game)
{
    init_main_menu(game);
    init_pause_menu(game);
    init_resolution_menu(game);
    init_volume_menu(game);
    init_sensitivity_menu(game);
    init_inventory_menu(game);
    game->transition.rect = sfRectangleShape_create();
    sfRectangleShape_setSize(game->transition.rect, (sfVector2f){
        game->game_variable.size_window.x, game->game_variable.size_window.y});
}

void init_game_variable(game_t *game)
{
    int *num = get_if_inspected();

    *num = 0;
    game->game_variable = (game_variable_t){0};
    game->game_variable.size_window = (sfVector2u){WINDOW_X, WINDOW_Y};
    game->game_variable.window = init_window(game->game_variable.size_window.x,
        game->game_variable.size_window.y, "wolf3d");
    game->game_variable.event = (sfEvent){0};
    game->game_variable.click_clock = sfClock_create();
    game->game_variable.event_clock = sfClock_create();
    game->game_variable.escape_clock = sfClock_create();
    game->game_variable.screen_clock = sfClock_create();
    game->game_variable.trans_clock = sfClock_create();
    game->game_variable.sprite_clock = sfClock_create();
    game->transition.is_in_transition = false;
    game->transition.delay = 0.0f;
    game->transition.alpha = 0;
}

void init_game_texture(game_t *game)
{
    game->all_text.level1_wall_1 =
    sfTexture_createFromFile("./assets/textures/wall.png", NULL);
    game->all_text.level1_ceiling =
    sfTexture_createFromFile("./assets/textures/ceiling.png", NULL);
    game->all_text.level1_floor =
    sfTexture_createFromFile("./assets/textures/floor2.png", NULL);
    game->all_text.floorpixel = sfVertexArray_create();
    sfVertexArray_setPrimitiveType(game->all_text.floorpixel, sfPoints);
    game->all_text.ceilpixel = sfVertexArray_create();
    sfVertexArray_setPrimitiveType(game->all_text.ceilpixel, sfPoints);
    game->is_in_pause = false;
    game->all_msg = NULL;
}

game_t *init_game(void)
{
    game_t *game = malloc(sizeof(game_t));

    game->player = malloc(sizeof(player_t));
    game->ui = (ui_manager_t){0};
    game->ui.font = sfFont_createFromFile("./assets/font/backroom_font.ttf");
    load(game);
    init_game_variable(game);
    init_game_texture(game);
    init_narrative_manager(game);
    init_ui(game);
    game->level = MAIN_MENU;
    init_sound(game);
    if (!game->player) {
        sfRenderWindow_destroy(game->game_variable.window);
        return 0;
    }
    game->room_manager = create_room_manager();
    if (!game->room_manager) {
        printf("Error: Failed to create room manager\n");
        free(game->player);
        sfRenderWindow_destroy(game->game_variable.window);
        return 0;
    }
    if (!load_all_rooms(game->room_manager)) {
        printf("Error: Failed to load room manager\n");
        free(game->player);
        sfRenderWindow_destroy(game->game_variable.window);
        return 0;
    }
    if (!load_special_rooms(game->room_manager)) {
        printf("Error: Failed to load special rooms\n");
        destroy_room_manager(game->room_manager);
        free(game->player);
        sfRenderWindow_destroy(game->game_variable.window);
        return 0;
        
    }
    game->map = NULL;
    game->map = calloc(1, sizeof(level_t));
    game->level = MAIN_MENU;
    create_enemy(BACTERIA, game, 0, (sfVector2f) {80, 112});
    return game;
}
