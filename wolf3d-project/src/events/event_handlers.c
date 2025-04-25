#include <SFML/Graphics.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    sfView *view;
    sfRenderWindow *window;
    int shaking; // Indique si l'écran est en train de trembler
    float shake_duration; // Durée du tremblement
    float shake_intensity; // Intensité du tremblement
    float shake_time; // Temps écoulé depuis le début du tremblement
} game_t;

void start_shake(game_t *game, float duration, float intensity) {
    game->shaking = 1;
    game->shake_duration = duration;
    game->shake_intensity = intensity;
    game->shake_time = 0.0f;
}

void update_shake(game_t *game) {
    if (game->shaking) {
        game->shake_time += 0.1f; // Incrémente le temps écoulé

        if (game->shake_time < game->shake_duration) {
            // Calcule un décalage aléatoire pour le tremblement
            float offset_x = ((rand() % 100) / 100.0f) * game->shake_intensity - (game->shake_intensity / 2);
            float offset_y = ((rand() % 100) / 100.0f) * game->shake_intensity - (game->shake_intensity / 2);

            // Applique le décalage à la vue
            sfView_move(game->view, (sfVector2f){offset_x, offset_y});
        } else {
            // Réinitialise la vue à sa position d'origine
            sfView_setCenter(game->view, (sfVector2f){WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2});
            game->shaking = 0; // Arrête le tremblement
        }
    }
}

void handle_events(game_t *game) {
    sfEvent event;
    while (sfRenderWindow_pollEvent(game->window, &event)) {
        if (event.type == sfEvtClosed) {
            sfRenderWindow_close(game->window);
        }
        // Déclenche le tremblement sur un événement spécifique
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeySpace) {
            start_shake(game, 1.0f, 10.0f); // Démarre le tremblement pendant 1 seconde avec une intensité de 10
        }
    }
}

int main() {
    srand(time(NULL)); // Initialise le générateur de nombres aléatoires

    // Initialisation de la fenêtre et de la vue
    sfRenderWindow *window = sfRenderWindow_create((sfVideoMode){800, 600, 32}, "Shaking Screen", sfResize | sfClose, NULL);
    sfView *view = sfView_create();
    sfView_setCenter(view, (sfVector2f){400, 300});
    sfView_setSize(view, (sfVector2f){800, 600});

    game_t game = {view, window, 0, 0.0f, 0.0f, 0.0f};

    while (sfRenderWindow_isOpen(window)) {
        handle_events(&game);
        update_shake(&game);

        sfRenderWindow_clear(window, sfBlack);
        sfRenderWindow_setView(window, game.view);
        // Dessinez vos éléments ici
        sfRenderWindow_display(window);
    }

    sfView_destroy(view);
    sfRenderWindow_destroy(window);
    return 0;
}