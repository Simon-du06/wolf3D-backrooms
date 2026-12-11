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

    #include <CSFML/Graphics.h>
    #include <CSFML/Audio.h>
    #include <math.h>
    #include <stdbool.h>
    #include <stdlib.h>
    #include <dirent.h>
    #include <string.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <time.h>
    #include "platform.h"

// ─────────────────────────────────────────────────────
// ▶ Constants
// ─────────────────────────────────────────────────────

    #define PROJECTION_HEIGHT 1080.0f
    #define PROJECTION_DIST 1080.0f
    #define MAX_QUESTS 7
    #define WINDOW_X 800
    #define WINDOW_Y 600
    #define TILE_SIZE 16
    #define FOV (M_PI / 3)
    #define NUM_RAYS 800
    #define MAX_RAY_DISTANCE 2048
    #define MAX_INVENTORY_ITEMS 15
    #define NB_WALL_TYPES 14
    #define SPAWN_X 16179
    #define SPAWN_Y 16132

    //minimap
    #define MINIMAP_SIZE 100
    #define VIEW_RANGE 7

    #define ROOM_PROBAB 7 // higher = less rooms
    #define ROOM_SIZE 16
    #define GOD_MODE 0

    //macro
    #define VECT (sfVector2f)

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
    HOTEL,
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
    EVENT_CHANGE_LEVEL,
    EVENT_ENEMY_TRIGGER,
    EVENT_DEL_ENEMY,
    EVENT_CHANGE_STATE,
    EVENT_SUPPR_BLOCK,
    EVENT_TRANSITION,
    EVENT_SCREEN_SHAKE,
    EVENT_ADD_ITEM,
    EVENT_RESPAWN_PLAYER
} event_type_t;

typedef enum {
    PAUSE_NORMAL,
    PAUSE_OPTION_OBJECTIVES,
    PAUSE_OPTION_SETTINGS,
} pause_menu_option_t;

typedef enum {
    MAIN_OPTIONS,
    MAIN_OPTION_SETTINGS
} main_menu_option_t;

typedef enum {
    GO_TO_THE_ELEVATOR,
    INSPECT_THE_ELEVATOR,
    FIND_THE_BOOK,
    GET_BACK_TO_THE_ELEVATOR,
    FIND_THE_ENGRENAGE,
    FIND_THE_ENGRENAGE_POOL,
    GET_BACK_TO_THE_ELEVATOR_2,
    RUN,
} narrative_event_type_t;

typedef enum {
    BACTERIA,
    TUNG_SAHUR,
    ENTITY_BULLET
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

typedef enum {
    RESOLUTION_1920X1080,
    RESOLUTION_800X600,
} resolution_t;

typedef enum {
    SETTINGS_IN,
    SETTINGS_VOLUME,
    SETTINGS_SENSITIVITY,
    SETTINGS_RESOLUTION,
    SETTINGS_BACK,
} settings_option_t;

typedef enum {
    BOOK,
    KNIFE,
    GUN
} which_item_t;

// ─────────────────────────────────────────────────────
// ▶ Core Structures
// ─────────────────────────────────────────────────────

typedef struct {
    int grid_start_x;
    int grid_start_y;
    int slot_size;
    int slot_gap_h;
    int slot_gap_v;
} inv_params_t;

typedef struct game_variable {
    int score;
    int health;
    int sanity;
    int stamina;
    int seconds;
    sfRenderWindow *window;
    sfView *view;
    sfVector2u size_window;
    sfEvent event;
    sfClock *click_clock;
    sfClock *event_clock;
    sfClock *escape_clock;
    sfClock *screen_clock;
    sfClock *trans_clock;
    sfClock *sprite_clock;
    sfClock *flashlight_clock;
    sfClock *weapons_clock;
    sfClock *timer_clock;
    sfClock *degat_clock;
    sfClock *mouvement;
} game_variable_t;

typedef struct block_s {
    float distance1;
    float distance2;
    int old_i;
    int new_i;
    float ray_angle1;
    float ray_angle2;
    float wall_height1;
    float wall_height2;
    int side1;
    int side2;
    int wall_type;
    sfVector2f hit_point1;
    sfVector2f hit_point2;
    float tex_u1;
    float tex_u2;
    float perp_distance1;
    float perp_distance2;
    int map_x1, map_y1;
    int map_x2, map_y2;
} block_t;

typedef struct {
    float start_angle;
    int side;
    int material;
    float increment_angle;
    sfVector2f hit_point;
    float *ray_dir;
    int map_x;
    int map_y;
    unsigned int i;
    float ray_angle;
}ray_info_t;

typedef struct all_text {
    sfTexture *level1_wall_1;
    sfTexture *level1_ceiling;
    sfTexture *level1_floor;
    sfTexture *hotel_wall_1;
    sfTexture *elevator;
    sfTexture *hotel_wall_2;
    sfTexture *bookshelve;
    sfTexture *hotel_floor;
    sfTexture *pool_wall;
    sfTexture *pool_floor;
    sfTexture *hotel_ceil;
} all_text_t;

typedef struct button_s {
    sfRectangleShape *rect;
    sfText *text;
    sfColor color;
    sfText *help_text;
    sfRectangleShape *help_rect;
    int offset;
} button_t;

typedef struct {
    float x;
    float y;
    float angle;
} player_t;

typedef struct {
    int **elevator;
    int **spawn;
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

// typedef struct objective_step {
//     char *description;
//     bool is_completed;
//     struct objective_step *next;
// } objective_step_t;

// typedef struct objective{
//     char *title;
//     bool is_main_objective;
//     char *required_item;
//     objective_step_t *steps;
//     struct objective *next;
// } objective_t;

// typedef struct {
//     objective_t *head;
//     int total_main_objectives;
//     int completed_main_objectives;
// } objective_list_t;

// ─────────────────────────────────────────────────────
// ▶ Audio
// ─────────────────────────────────────────────────────

typedef struct all_sound_effect {
    sfMusic *gunshot;
    sfMusic *click;
    sfMusic *main_music;
    sfMusic *elevator;
    sfMusic *hotel_room;
    sfMusic *pool_room;
    sfMusic *buzzing;
    sfMusic *reload;
    sfMusic *empty;
} all_sound_effects_t;

// ─────────────────────────────────────────────────────
// ▶ Visual
// ─────────────────────────────────────────────────────

typedef struct {
    float width;        // Largeur du panel
    float height;       // Hauteur du panel
    float x;            // Position X
    float y;            // Position Y
    float title_y;      // Position Y du titre
    unsigned int title_size;  // Taille du texte du titre
    const char *title_text;   // Texte du titre
    sfFont *font;       // Police utilisée
    sfVector2u win_size; // Taille de la fenêtre
} panel_info_t;

typedef struct {
    sfTexture *wall_textures[NB_WALL_TYPES];
    sfFont *main_font;
} assets_t;

typedef struct screen_msg {
    sfText *text;
    float time_appear;
    struct screen_msg *next;
} screen_msg_t;

typedef struct {
    float music_volume;
    float sfx_volume;
    resolution_t resolution;
    float mouse_sensitivity;
    bool flashlight_on;
} settings_t;

typedef struct weapon_s {
    sfVector2f position;
    sfTexture *texture;
    sfSprite *sprite;
    sfVector2f scale;
    sfIntRect rect;
    sfVector2f target_position;
    which_item_t type;
    int nb_frames;
    int nb_bullets;
} weapon_t;

typedef struct {
    int id;
    sfTexture *texture;
    sfSprite *icon;
} inventory_ui_item_t;

typedef struct {
    sfRectangleShape *panel;
    sfText *title;
    sfText *chapter_text;
    sfText *objective_label;
    sfText *objective_text;
    button_t back;
} objective_ui_t;

typedef struct {
    sfText *title;
    button_t res_1920;
    button_t res_800;
    button_t back;
    sfRectangleShape *panel;
} resolution_ui_t;

typedef struct {
    sfText *title;
    button_t minus;
    button_t plus;
    button_t sfx_minus;
    button_t sfx_plus;
    button_t back;
    sfText *sfx_label;
    sfText *sfx_value_text;
    sfText *value_text;
    sfRectangleShape *panel;
} volume_ui_t;

typedef struct {
    sfText *title;
    button_t minus;
    button_t plus;
    button_t back;
    sfText *value_text;
    sfRectangleShape *panel;
} sensitivity_ui_t;

typedef struct {
    sfText *title;
    button_t volume;
    button_t sensitivity;
    button_t resolution;
    button_t back;
    sfRectangleShape *panel;
    settings_option_t selected_option;
} settings_ui_t;

typedef struct {
    inventory_ui_item_t ui_items[MAX_INVENTORY_ITEMS];
    button_t all_inv[MAX_INVENTORY_ITEMS];
    int selected_id;
    sfRectangleShape *panel;
    sfVector2f position;
    int nb_item;
    bool is_visible;
} inventory_ui_t;

typedef struct jumpscare {
    jumpscare_type_t type;  // Type de jumpscare
    sfTexture *image;       // Image à afficher (si applicable)
    sfSprite *sprite;       // Sprite à dessiner à l’écran
    float duration;         // Durée du jumpscare en secondes
    bool has_played;        // Pour éviter de rejouer un jumpscare
    float trigger_radius;   // Zone de déclenchement (distance au joueur)
    sfVector2f position;    // Position du jumpscare
    int delay;              // Délai avant d'afficher le jumpscare
    struct jumpscare *next; // Système chaîné pour plusieurs jumpscares
} jumpscare_t;

typedef struct {
    sfSprite *background_s;
    sfTexture *background_t;
    sfText *title;
    button_t play;
    button_t settings;
    button_t quit;
    main_menu_option_t selected_option;
} main_menu_t;

typedef struct {
    pause_menu_option_t selected;
    objective_ui_t objective_ui;
    sfRectangleShape *panel;
    sfText *title;
    button_t resume;
    button_t objective;
    button_t settings;
    button_t quit;
} pause_menu_t;

typedef struct {
    sfTexture *healbar;
    sfSprite *healbar_sprite;
    sfRectangleShape *rect_heal;
    sfVector2f og_size;
    sfText *timer;
} player_ui_t;

typedef struct {
    weapon_t knife;
    weapon_t gun;
    pause_menu_t pause_menu_ui;
    inventory_ui_t inventory_ui;
    settings_ui_t settings_ui;
    resolution_ui_t resolution_ui;
    volume_ui_t volume_ui;
    sensitivity_ui_t sensitivity_ui;
    main_menu_t main_menu;
    player_ui_t pl_ui;
    sfFont *font;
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
    int nb_frames;
    ennemies_t type;
    float speed;
    struct enemy_s *next;
} enemy_t;

typedef struct event {
    event_type_t type;
    void *data;
    float delay;
    struct event *next;
} event_t;

typedef struct {
    sfVector2f pos;
    int material;
} middle_look_t;

typedef struct {
    enemy_t *enemies;
    is_special_room_t is_player_is_in_sp_room;
    middle_look_t what_block_looking;
} level_t;

typedef struct narrative_event {
    narrative_event_type_t type;
    void *data;
    int (*is_event_finished)(void *game);
    struct narrative_event *next;
} narrative_event_t;

typedef struct {
    narrative_event_t *quest;
    char current_chapter[70];
    char objectif[70];
    int chapter;
} narrative_manager_t;

typedef struct {
    sfColor color;
    sfRectangleShape *rect;
    bool is_in_transition;
    int alpha;
    float delay;
    float mid_delay;
} transition_t;

typedef struct {
    float head_bob_time;
    bool is_moving;
    float bob_intensity;
    float offset;
} head_bob_t;

typedef struct {
    float intensity;
    float duration;
    float time_left;
    bool is_active;
    sfClock *shake_clock;
} screen_shake_t;

typedef struct {
    sfEvent event;
    player_t *player;
    level_t info_level;
    settings_t settings;
    game_state_t level;
    screen_msg_t *all_msg;
    ui_manager_t ui;
    event_t *events_manager;
    narrative_manager_t narrative;
    game_variable_t game_variable;
    all_sound_effects_t sound_effects;
    all_text_t all_text;
    room_manager_t *room_manager;
    bool is_in_pause;
    bool is_attacking;
    bool is_reloading;
    bool is_running;
    transition_t transition;
    screen_shake_t screen_shake;
    head_bob_t head;
    sfShader *flashlightShader;
    sfTexture *tung_sahur_texture;
    sfTexture *bacteria_texture;
    sfTexture *bullet_texture;
    sfShader *floor_ceiling_shader;
    sfRectangleShape *floor_ceiling_rect;

} game_t;

// ─────────────────────────────────────────────────────
// ▶ Utils
// ─────────────────────────────────────────────────────

typedef struct dda_params_s {
    int step_y;
    int map_x;
    int map_y;
    float delta_dist_x;
    float delta_dist_y;
    float side_dist_x;
    float side_dist_y;
    int step_x;
    float wall_x;  // Add this
    float wall_y;  // Add this
    float ray_angle;
} dda_params_t;

// rendering

typedef struct {
    sfVector2u win;
    sfVector2u floor_tex_size;
    sfVector2u ceiling_tex_size;
    float texture_scale;
} floor_ceiling_params_t;

typedef struct {
    sfVector2f raydirleft;
    sfVector2f raydirright;
    float row_distance;
    sfVector2f floor_step;
    sfVector2f floor;
} ray_params_t;

typedef struct {
    sfVertex *floor;
    sfVertex *ceiling;
} vertex_arrays_t;

// ─────────────────────────────────────────────────────
// ▶ Memory Management
// ─────────────────────────────────────────────────────

typedef struct malloc_s {
    void *ptr;
    struct malloc_s *next;
} malloc_t;

typedef struct fc_params_s {
    unsigned int x;
    unsigned int y;
    float tx;
    float ty;
} fc_params_t;

typedef int (*update_func_t)(game_t *, char *, char **);

typedef struct {
    const char *token;
    update_func_t func;
} token_func_pair_t;

void *my_malloc(size_t size);
void free_all(void);
void my_free(void *ptr);

// ─────────────────────────────────────────────────────
// ▶ Prototypes
// ─────────────────────────────────────────────────────

// Step 00 - Utilities
void init_text(sfText **text, const char *string, sfFont *font);
button_t create_button(sfVector2i pos, sfVector2i vector, char *msg,
    game_t *game);
sfVector2f get_central_pos(sfRenderWindow *window, int size, float offset);
int size_scaled(sfRenderWindow *window);
void center_button_rect(sfRenderWindow *window, button_t *button, float y);
int is_clock_good(sfClock **clock, float delay);
void analyse_events(sfRenderWindow *window, sfEvent *event, game_t *game);
sfVector2i get_size_rect(sfRenderWindow *window, int sizex, int sizey);

// Step 01 - Initialisation
game_t *init_game(void);
void init_narrative_manager(game_t *game);
void init_pause_menu(game_t *game);
void init_main_menu(game_t *game);
void init_inventory_menu(game_t *game);
void init_sound(game_t *game);
void init_resolution_menu(game_t *game);
void init_volume_menu(game_t *game);
void init_sensitivity_menu(game_t *game);
void init_ui(game_t *game);
sfRenderWindow *init_window(unsigned int width,
    unsigned int height, const char *title);
void init_objective_ui(game_t *game);
int load(game_t *game);
int associate_value(char *token, game_t *game, char **ptr);
void render_transition(game_t *game);

button_t create_button(sfVector2i pos, sfVector2i vector, char *msg,
    game_t *game);
void init_settings(game_t *game);
void init_texture(sfSprite **sprite, sfTexture **texture,
    const char *path, sfRenderWindow *window);
void setup_panel(sfRectangleShape **panel, panel_info_t *info);
void setup_title(sfText **title, panel_info_t *info);
panel_info_t create_panel_info(game_t *game, sfVector2f ratio,
    const char *title_text, unsigned int size_div);
float cast_sprite_ray(game_t *game, float ray_angle, int *material);

/* Menu initialization functions */
void init_resolution_menu(game_t *game);
void init_settings_ui(game_t *game);
void init_volume_menu(game_t *game);
void init_sensitivity_menu(game_t *game);
void init_main_menu(game_t *game);
void init_some_button(game_t *game);
void init_other_button(game_t *game);
void init_settings_buttons(settings_ui_t *set_ui,
    game_t *game, panel_info_t *info);
void update_scenario(game_t *game);
void init_pl_ui(game_t *game);

// Step 02 - Raycasting
void draw_floor_and_ceiling(sfRenderWindow *window, game_t *game);
void destroy_game(game_t *game);
void init_player(player_t *player);
int is_wall(room_manager_t *manager, int x, int y, game_t *game);
bool is_visible(game_t *game, enemy_t *e);

// Step 02 - Raycasting
void cast_all_rays(game_t *game);

// Step 03 - Rendering
void render(game_t *game);
void render_wall_column(sfRenderWindow *window, int column,
    float wall_height, sfColor color);
void render_wall_convex(sfRenderWindow *window,
    block_t *block, int material, game_t *game);
void which_main_menu(game_t *game);
void wich_settings_menu(game_t *game);
void render_pause_menu(game_t *game);

// Step 04 - Update
int click_on_button_resolution(game_t *game);
int click_on_button_sensitivity(game_t *game);
int click_on_button_settings(game_t *game);
int click_on_button_volume(game_t *game);
void check_click_pause(game_t *game);
void quit_game(game_t *game);
int which_settings_menu(game_t *game);
void update_sound(game_t *game);
void update_all_screen_msg_positions(game_t *game);
void update_timer(game_t *game);

// Step 05 - Check_if_event_finished
void check_event_list(game_t *game);
void create_and_add_event(game_t *game, void *data,
    float delay, event_type_t type);
int is_event_1_is_finished(void *game);
int is_event_2_is_finished(void *game);
int is_event_3_is_finished(void *game);
int is_event_4_is_finished(void *game);
int is_event_5_is_finished(void *game);
int is_event_6_is_finished(void *game);
int is_event_7_is_finished(void *t);
int *get_if_inspected(void);
void screen_shake_event(game_t *game, int params);
void update_volume_values(game_t *game);

// Step 06 - User interaction
int click_on_button(game_t *game);
void check_screen_msg(game_t *game);
void create_screen_msg(game_t *game, char const *text, float time_appear);
void render_screen_msg(game_t *game);
void check_in_sp_room(game_t *game);
void draw_floor_and_ceiling_shader(sfRenderWindow *window, game_t *game);
void update_floor_ceiling_rect(game_t *game);

// Step 07 - Destroy

void destroy_all_ui_menus(game_t *game);

int get_map_material(room_manager_t *manager, int map_y,
    int map_x, game_t *game);
int add_room(room_manager_t *manager, float u, float v);
float dot(float x, float y, float a, float b);
float noise(float x, float y);
float sign_norm(float x);
float fract(float x);
void rotate(sfVector2f vec, float angle, float *result_x, float *result_y);
int **parse_room_file(int i);
int **parse_room_file_from_path(char *path);
void add_item_to_inv(game_t *game, which_item_t item);
void add_item_at(game_t *game, which_item_t item, int i);

// Room Manager
room_manager_t *create_room_manager(void);
int load_all_rooms(room_manager_t *manager);
int load_special_rooms(room_manager_t *manager);
void destroy_room_manager(room_manager_t *manager);
void free_room_layout(int **layout);
int get_room_tile(room_manager_t *manager, int room_index, int x, int y);
int count_files_in_rooms_folder(void);
void save(game_t *game);
int *create_block_data(int x, int y, int block_type, game_state_t room);
void init_floor_ceiling_shader(game_t *game);

// From minimap.c
void display_minimap(game_t *game);
void create_tung_sahur(game_t *game, float delay, sfVector2f pos);

void create_bacteria(game_t *game, float delay,
    sfVector2f pos);
void create_bullet(game_t *game, sfVector2f pos);
void init_sfx(game_t *game, panel_info_t *panel_info);

int update_sfx(game_t *game, char *token, char **ptr);
int update_stam(game_t *game, char *token, char **ptr);
int update_h(game_t *game, char *token, char **ptr);
void init_volume_minus_button(volume_ui_t *vol_ui, game_t *game,
    panel_info_t *info, float btn_y);
void change_level(game_t *game);
int update_sens(game_t *game, char *token, char **ptr);

int update_music(game_t *game, char *token, char **ptr);

// From enemies.c
enemy_t *init_ennemy(char *path, sfIntRect rect, sfVector2f scale);
void create_enemy(ennemies_t type, game_t *game, float delay, sfVector2f pos);
void set_sprite_x(game_t *game, enemy_t *e, float angle_to_enemy);
void draw_enemy(game_t *game, float ray_angle, float wall_dist);
void delete_enemy(game_t *game, sfVector2f *pos);
void move_all_enemies(game_t *game);
void handle_player_death(game_t *game);

// From weapons feature
void create_knife(game_t *game);
void create_gun(game_t *game);
void draw_weapon(game_t *game, weapon_t *weapon, float delay);
void update_score(game_t *game, enemy_t *e);
void delete_all_enemy_by(game_t *game, ennemies_t type);
void create_all_thung(game_t *game);
void update_obj_label(game_t *game);

void stop_or_resume_clock(game_t *game, int stop_or_resume);

/* flashlight */

sfShader *load_flashlight_shader(void);
void draw_flashlight(game_t *game);
void update_flashlight(game_t *game);

int is_wall(room_manager_t *manager, int x, int y, game_t *game);

/* Texture management */
sfTexture *get_floor_tex_from_lev(game_t *game);
sfTexture *get_ceil_text_from_lev(game_t *game);
sfTexture *get_texture_for_material(game_t *game, int material);

/* Floor and ceiling rendering */
void draw_floor_and_ceiling(sfRenderWindow *window, game_t *game);

/* Wall rendering */
void render_wall_convex(sfRenderWindow *window, block_t *block,
    int material, game_t *game);
float cast_single_ray(game_t *game, float ray_angle,
    int *material, ray_info_t *ray_info);

/* Player movement */
void try_move_player(game_t *game, player_t *player, float new_x, float new_y);
void update_player(game_t *game, player_t *player);
void destroy_narrative(game_t *game);
void init_sfx_label(volume_ui_t *vol_ui, panel_info_t *info,
    float sfx_label_y, sfFloatRect *bounds);
void init_volume_sfx_controls(volume_ui_t *vol_ui, game_t *game,
    panel_info_t *info, float sfx_btn_y);
void init_volume_sfx_value(volume_ui_t *vol_ui,
    panel_info_t *info, float sfx_btn_y);
char *create_room_filename(int room_number);

#endif /* _WOLF_ */
