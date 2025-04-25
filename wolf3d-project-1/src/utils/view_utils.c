#include <SFML/Graphics.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    sfRenderWindow *window;
    sfView *view;
    int shaking; // Indique si l'écran doit trembler
    float shake_duration; // Durée de la secousse
    float shake_intensity; // Intensité de la secousse
    float shake_time; // Temps écoulé depuis le début de la secousse
} game_t;

void start_shake(game_t *game, float duration, float intensity) {
    game->shaking = 1;
    game->shake_duration = duration;
    game->shake_intensity = intensity;
    game->shake_time = 0;
}

void update_shake(game_t *game) {
    if (game->shaking) {
        // Augmenter le temps écoulé
        game->shake_time += 0.016f; // Supposons que la boucle de jeu s'exécute toutes les 16 ms

        // Vérifier si la durée de la secousse est écoulée
        if (game->shake_time >= game->shake_duration) {
            game->shaking = 0; // Arrêter la secousse
            sfView_setCenter(game->view, (sfVector2f){WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2}); // Réinitialiser la vue
            return;
        }

        // Calculer un décalage aléatoire pour la secousse
        float offset_x = (rand() % (int)(game->shake_intensity * 2)) - game->shake_intensity;
        float offset_y = (rand() % (int)(game->shake_intensity * 2)) - game->shake_intensity;

        // Appliquer le décalage à la vue
        sfVector2f center = sfView_getCenter(game->view);
        sfView_setCenter(game->view, (sfVector2f){center.x + offset_x, center.y + offset_y});
    }
}

int main() {
    // Initialisation de la fenêtre et de la vue
    sfRenderWindow *window = sfRenderWindow_create((sfVideoMode){800, 600}, "Shaking Screen Example", sfResize | sfClose, NULL);
    sfView *view = sfView_create();
    sfView_setSize(view, (sfVector2f){800, 600});
    sfView_setCenter(view, (sfVector2f){400, 300});

    game_t game = {window, view, 0, 0, 0, 0};

    // Boucle de jeu
    while (sfRenderWindow_isOpen(window)) {
        sfEvent event;
        while (sfRenderWindow_pollEvent(window, &event)) {
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);
            // Déclencher la secousse sur un événement spécifique
            if (event.type == sfEvtKeyPressed && event.key.code == sfKeySpace) {
                start_shake(&game, 0.5f, 10.0f); // Secousse de 0.5 seconde avec une intensité de 10
            }
        }

        // Mettre à jour la secousse
        update_shake(&game);

        // Appliquer la vue
        sfRenderWindow_setView(window, game.view);

        // Dessiner votre scène ici

        sfRenderWindow_display(window);
    }

    // Nettoyage
    sfView_destroy(view);
    sfRenderWindow_destroy(window);
    return 0;
}