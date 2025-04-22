/*
** EPITECH PROJECT, 2025
** include
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#ifndef _WOLF_
    #define _WOLF_

// ─────────────────────────────────────────────────────
// ▶ Includes
// ─────────────────────────────────────────────────────

    #include <SFML/Graphics.h>
    #include <SFML/Audio.h>
    #include <math.h>
    #include <stdbool.h>
    #include <stdlib.h>
    #include <dirent.h>
    #include <string.h>
    #include <stdio.h>
    #include <stdlib.h>

// ─────────────────────────────────────────────────────
// ▶ Constants
// ─────────────────────────────────────────────────────

    #define WINDOW_X 800
    #define WINDOW_Y 600
    #define TILE_SIZE 32
    #define FOV (M_PI / 3)
    #define NUM_RAYS 800
    #define MAX_RAY_DISTANCE 2048
    #define MAX_INVENTORY_ITEMS 10
    #define NB_WALL_TYPES 14
    #define MINIMAP_SIZE 100
    #define ROOM_PROBAB 10 // higher = less rooms
    #define ROOM_SIZE 16
    #define GOD_MODE 0

// ─────────────────────────────────────────────────────
// ▶ Enums
// ─────────────────────────────────────────────────────

typedef enum {
    EMPTY,
    LEVEL_1_STANDART_WALL_1,
    LEVEL_1_STANDART_WALL_2,
    LEVEL_1_DRAWING_1,
    LEVEL_1_DRAWING_2,
    LEVEL_1_DRAWING_3,
    POOL_ROOM_WALL_1,
    POOL_ROOM_WALL_2,
    RUN_WALL_1,
    RUN_WALL_2,
    MACABRE_ROOM_1,
    MACABRE_ROOM_2,
    BOOK_ROOM_WALL_1,
    BOOK_ROOM_WALL_2,
    PIPE_ROOM_WALL_1,
    PIPE_ROOM_WALL_2,
} wall_type_t;

typedef enum {
    STANDARD,
    BOOK_ROOM,
    MACABRE_ROOM,
    PIPE_ROOM,
} is_special_room_t;

typedef enum {
    MAIN_MENU,
    SETTINGS,
    TRANSITION,
    REAL_WORLD,
    IN_ELEVATOR,
    LEVEL_1,
    POOL_ROOMS,
    RUN_LEVEL,
    GAME_OVER,
    PAUSE,
} game_state_t;

typedef enum {
    EVENT_MESSAGE,
    EVENT_TELEPORT,
    EVENT_PLAY_SOUND,
    EVENT_LOAD_LEVEL,
    EVENT_ENEMY_TRIGGER,
    EVENT_CHANGE_STATE,
    EVENT_ADD_OBJECTIVE,
} event_type_t;

typedef enum {
    PAUSE_OPTION_RESUME,
    PAUSE_OPTION_OBJECTIVES,
    PAUSE_OPTION_SETTINGS,
    PAUSE_OPTION_QUIT,
    PAUSE_OPTION_COUNT
} pause_menu_option_t;

typedef enum {
    NARRATIVE_EVENT_DIALOGUE,
    NARRATIVE_EVENT_CUTSCENE,
    NARRATIVE_EVENT_OBJECTIVE_UPDATE,
    NARRATIVE_EVENT_LEVEL_UNLOCK,
    NARRATIVE_EVENT_JUMPSCARE
} narrative_event_type_t;

typedef enum {
    BACTERIA,
    TUNG_SAHUR,
} ennemies_t;

typedef enum {
    ENEMY_IDLE,
    ENEMY_PATROLLING,
    ENEMY_ALERTED,
    ENEMY_CHASING,
    ENEMY_LOST,
} enemy_state_t;

typedef enum {
    JS_IMAGE_FLASH,
    JS_ANIMATED,
    JS_SOUND_ONLY,
    JS_COMBINED
} jumpscare_type_t;

// ─────────────────────────────────────────────────────
// ▶ Core Structures
// ─────────────────────────────────────────────────────

typedef struct {
    float x;
    float y;
    float angle;
} player_t;

typedef struct {
    int ***room_layouts;
    int room_count;
} room_manager_t;

typedef struct {
    game_state_t state;
    game_state_t next_state;
    float transition_timer;
    bool in_transition;
} state_manager_t;

typedef struct {
    char *name;
    bool is_found;
} item_t;

typedef struct {
    item_t items[MAX_INVENTORY_ITEMS];
    int item_count;
} inventory_t;

typedef struct objective_step {
    char *description;
    bool is_completed;
    struct objective_step *next;
} objective_step_t;

typedef struct objective {
    char *title;
    bool is_main_objective;
    char *required_item;
    objective_step_t *steps;
    struct objective *next;
} objective_t;

typedef struct {
    objective_t *head;
    int total_main_objectives;
    int completed_main_objectives;
} objective_list_t;

typedef struct {
    pause_menu_option_t selected;
    bool is_active;
} pause_menu_t;

// ─────────────────────────────────────────────────────
// ▶ Audio
// ─────────────────────────────────────────────────────

typedef struct sound_effect {
    sfSound *sound;
    sfSoundBuffer *buffer;
    char *path;
} sound_effect_t;

typedef struct all_sound_effect {
    sound_effect_t *scary_voice;
    sound_effect_t *door_open;
    sound_effect_t *door_close;
    sound_effect_t *door_knock;
    sound_effect_t *footsteps;
    sound_effect_t *sizzling;
    sound_effect_t *scream;
} all_sound_effects_t;

// ─────────────────────────────────────────────────────
// ▶ Visual
// ─────────────────────────────────────────────────────

typedef struct {
    sfTexture *wall_textures[NB_WALL_TYPES];
    sfFont *main_font;
} assets_t;

typedef struct screen_msg {
    sfVector2f pos;
    char *text;
    int time_appear;
    struct screen_msg *next;
} screen_msg_t;

typedef struct {
    float music_volume;
    float sfx_volume;
    bool fullscreen;
    float mouse_sensitivity;
} settings_t;

typedef struct {
    char *name;
    sfSprite *icon;
    sfText *text_label;
    bool is_selected;
} inventory_ui_item_t;

typedef struct {
    inventory_ui_item_t ui_items[MAX_INVENTORY_ITEMS];
    int selected_index;
    sfRectangleShape *panel;
    sfVector2f position;
    bool is_visible;
} inventory_ui_t;

typedef struct jumpscare {
    jumpscare_type_t type;  // Type de jumpscare
    sfTexture *image;       // Image à afficher (si applicable)
    sfSprite *sprite;       // Sprite à dessiner à l’écran
    sound_effect_t *sound;  // Son effrayant à jouer
    float duration;         // Durée du jumpscare en secondes
    bool has_played;        // Pour éviter de rejouer un jumpscare
    float trigger_radius;   // Zone de déclenchement (distance au joueur)
    sfVector2f position;    // Position du jumpscare
    int delay;              // Délai avant d'afficher le jumpscare
    struct jumpscare *next; // Système chaîné pour plusieurs jumpscares
} jumpscare_t;

typedef struct {
    pause_menu_t pause_menu;
    objective_list_t *objectives;
    settings_t settings;
    inventory_ui_t inventory_ui;
} ui_manager_t;

// ─────────────────────────────────────────────────────
// ▶ Gameplay
// ─────────────────────────────────────────────────────

typedef struct enemy_s {
    sfVector2f position;
    sfTexture *texture;
    sfSprite *sprite;
    sfVector2f scale;
    sfIntRect rect;
    enemy_state_t state;
    float detection_radius;
    float chase_speed;
    sfVector2f target_position;
    float lost_timer;
    bool is_active;
    struct enemy_s *next;
} enemy_t;

typedef struct event {
    sfVector2i position;
    event_type_t type;
    void *data;
    bool triggered;
    struct event *next;
} event_t;

typedef struct chunk {
    wall_type_t **map;
    int **hight;
    int **exits;
    bool is_loaded;
    is_special_room_t type;
    struct chunk *north;
    struct chunk *east;
    struct chunk *west;
    struct chunk *south;
} chunk_t;

typedef struct {
    game_state_t current_level;
    chunk_t *active_chunks;
    enemy_t *enemies;
    event_t *events;
    objective_t *objectives;
} level_t;

typedef struct narrative_event {
    narrative_event_type_t type;
    float trigger_time;
    bool triggered;
    void *data;
    struct narrative_event *next;
} narrative_event_t;

typedef struct {
    narrative_event_t *events;
    int current_chapter;
    float time_in_chapter;
    bool is_paused;
} narrative_manager_t;

typedef struct {
    sfRenderWindow *window;
    sfEvent event;
    player_t *player;
    level_t *map;
    game_state_t level;
    ui_manager_t ui;
    narrative_manager_t narrative;
    room_manager_t *room_manager;
} game_t;

// ─────────────────────────────────────────────────────
// ▶ Utils
// ─────────────────────────────────────────────────────

typedef struct dda_params_s {
    int map_x;
    int map_y;
    float side_dist_x;
    float side_dist_y;
    float delta_dist_x;
    float delta_dist_y;
    int step_x;
    int step_y;
} dda_params_t;

// ─────────────────────────────────────────────────────
// ▶ Prototypes
// ─────────────────────────────────────────────────────

// Step 01 - Initialisation
int init_game(game_t *game);
void destroy_game(game_t *game);
void init_player(player_t *player);
int is_wall(room_manager_t *manager, int x, int y);
void draw_floor_and_ceiling(sfRenderWindow *window);

// Step 02 - Raycasting
void cast_all_rays(game_t *game);
float cast_single_ray(game_t *game, float ray_angle, int *material);

// Step 03 - Rendering
void render_wall_column(sfRenderWindow *window, int column,
    float wall_height, sfColor color);

// Step 04 - Update
void update_player(game_t *game, player_t *player);

int get_map_material(room_manager_t *manager, int map_y, int map_x);
int add_room(room_manager_t *manager, float u, float v);
float dot(float x, float y, float a, float b);
float noise(float x, float y);
float sign_norm(float x);
float fract(float x);
void rotate(sfVector2f vec, float angle, float *result_x, float *result_y);
int **parse_room_file(int i);

// Room Manager
room_manager_t *create_room_manager(void);
int load_all_rooms(room_manager_t *manager);
void destroy_room_manager(room_manager_t *manager);
void free_room_layout(int **layout);
int get_room_tile(room_manager_t *manager, int room_index, int x, int y);
int count_files_in_rooms_folder(void);

// From minimap.c
void display_minimap(game_t *game);

// From enemies.c
enemy_t *init_ennemy(char *path, sfIntRect rect, sfVector2f scale);
void create_ennemy(ennemies_t type, game_t *game, float delay, sfVector2f pos);

#endif /* _WOLF_ */
