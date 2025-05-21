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

    window = sfRenderWindow_create(video_mode, title, sfClose, NULL);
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
    init_pl_ui(game);
}

static void create_clock(game_t *game)
{
    game->game_variable.click_clock = sfClock_create();
    game->game_variable.event_clock = sfClock_create();
    game->game_variable.escape_clock = sfClock_create();
    game->game_variable.screen_clock = sfClock_create();
    game->game_variable.trans_clock = sfClock_create();
    game->game_variable.sprite_clock = sfClock_create();
    game->game_variable.flashlight_clock = sfClock_create();
    game->game_variable.weapons_clock = sfClock_create();
    game->game_variable.timer_clock = sfClock_create();
    game->screen_shake.shake_clock = sfClock_create();
}

void init_game_variable(game_t *game)
{
    int *num = get_if_inspected();

    *num = 0;
    create_clock(game);
    game->game_variable.size_window = (sfVector2u){WINDOW_X, WINDOW_Y};
    game->game_variable.window = init_window(game->game_variable.size_window.x,
        game->game_variable.size_window.y, "wolf3d");
    game->game_variable.event = (sfEvent){0};
    game->game_variable.score = 0;
    game->game_variable.seconds = 0;
    game->transition.is_in_transition = false;
    game->transition.delay = 0.0f;
    game->transition.alpha = 0;
    game->screen_shake.intensity = 0.0f;
    game->screen_shake.duration = 0.0f;
    game->screen_shake.time_left = 0.0f;
    game->screen_shake.is_active = false;
}

static init_other_text(game_t *game)
{
    game->all_text.bookshelve =
    sfTexture_createFromFile("./assets/textures/bookshelf.png", NULL);
    game->all_text.hotel_floor =
    sfTexture_createFromFile("./assets/textures/floor.png", NULL);
    game->all_text.pool_floor =
    sfTexture_createFromFile("./assets/textures/poolroom2.png", NULL);
    game->all_text.pool_wall =
    sfTexture_createFromFile("./assets/textures/poolrooms.png", NULL);
    game->all_text.hotel_ceil =
    sfTexture_createFromFile("./assets/textures/hoteil_ceil.png", NULL);
}

void init_game_texture(game_t *game)
{
    game->all_text.level1_wall_1 =
    sfTexture_createFromFile("./assets/textures/wall.png", NULL);
    game->all_text.level1_ceiling =
    sfTexture_createFromFile("./assets/textures/ceiling.png", NULL);
    game->all_text.level1_floor =
    sfTexture_createFromFile("./assets/textures/floor2.png", NULL);
    game->all_text.hotel_wall_1 =
    sfTexture_createFromFile("./assets/textures/hotel_wall_1.png", NULL);
    game->all_text.elevator =
    sfTexture_createFromFile("./assets/textures/elevator.png", NULL);
    game->all_text.hotel_wall_2 =
    sfTexture_createFromFile("./assets/textures/hotel_wall_2.png", NULL);
    init_other_text(game);
    game->is_in_pause = false;
    game->all_msg = NULL;
    sfTexture_setRepeated(game->all_text.level1_floor, sfTrue);
    sfTexture_setRepeated(game->all_text.level1_ceiling, sfTrue);
}

static void init_level_info(game_t *game)
{
    float x;
    float y;

    game->info_level.what_block_looking.material = 0;
    game->info_level.what_block_looking.pos = (sfVector2f){0, 0};
    game->info_level.is_player_is_in_sp_room = STANDARD;
    game->level = MAIN_MENU;
    game->info_level.enemies = NULL;
    create_enemy(BACTERIA, game, 0, (sfVector2f) {16158, 16101});
    for (int i = 0; i < 5; ++i) {
        x = 13000 + (rand() % 8000);
        y = 13000 + (rand() % 8000);
        create_enemy(TUNG_SAHUR, game, 0, (sfVector2f){x, y});
    }
}

void init_enemy_textures(game_t *game)
{
    game->tung_sahur_texture = sfTexture_createFromFile(
        "assets/sprites/tung_tung_sahur.png", NULL);
    game->bacteria_texture = sfTexture_createFromFile(
        "assets/sprites/bacteria_walk.png", NULL);
    game->bullet_texture = sfTexture_createFromFile(
        "assets/sprites/bullet.png", NULL);
}

static void init_all(game_t *game)
{
    game->player = malloc(sizeof(player_t));
    game->ui = (ui_manager_t){0};
    game->ui.font = sfFont_createFromFile("./assets/font/backroom_font.ttf");
    game->is_attacking = false;
    load(game);
    init_game_variable(game);
    init_game_texture(game);
    init_narrative_manager(game);
    init_ui(game);
    update_volume_values(game);
    init_enemy_textures(game);
    init_level_info(game);
    init_sound(game);
    init_floor_ceiling_shader(game);
    game->flashlightShader = load_flashlight_shader();
    game->settings.flashlight_on = true;
}

static int check_error_room(game_t *game)
{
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
    return 1;
}

game_t *init_game(void)
{
    game_t *game = malloc(sizeof(game_t));

    init_all(game);
    if (!game->player) {
        sfRenderWindow_destroy(game->game_variable.window);
        return 0;
    }
    game->room_manager = create_room_manager();
    if (!check_error_room(game))
        exit(1);
    return game;
}
