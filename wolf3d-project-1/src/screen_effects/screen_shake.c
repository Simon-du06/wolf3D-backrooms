#include <SFML/Graphics.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    sfRenderWindow *window;
    sfView *view;
    int shaking; // Indique si l'écran est en train de trembler
    float shake_duration; // Durée de la secousse
    float shake_intensity; // Intensité de la secousse
    float shake_time; // Temps écoulé depuis le début de la secousse
} game_t;

void start_shake(game_t *game, float duration, float intensity) {
    game->shaking = 1;
    game->shake_duration = duration;
    game->shake_intensity = intensity;
    game->shake_time = 0.0f;
}

void update_shake(game_t *game, float delta_time) {
    if (game->shaking) {
        game->shake_time += delta_time;

        if (game->shake_time < game->shake_duration) {
            // Calculer un déplacement aléatoire pour la secousse
            float offset_x = ((rand() % 200) - 100) / 100.0f * game->shake_intensity;
            float offset_y = ((rand() % 200) - 100) / 100.0f * game->shake_intensity;

            // Appliquer le décalage à la vue
            sfVector2f offset = {offset_x, offset_y};
            sfView_move(game->view, offset);
        } else {
            // Réinitialiser la vue
            sfView_setCenter(game->view, (sfVector2f){800 / 2, 600 / 2}); // Remplacez par le centre de votre vue
            game->shaking = 0; // Fin de la secousse
        }
    }
}

int main() {
    srand(time(NULL)); // Initialiser le générateur de nombres aléatoires

    // Initialisation de la fenêtre et de la vue
    game_t game;
    game.window = sfRenderWindow_create((sfVideoMode){800, 600, 32}, "Shaking Screen", sfResize | sfClose, NULL);
    game.view = sfView_create();
    sfView_setSize(game.view, (sfVector2f){800, 600});
    sfView_setCenter(game.view, (sfVector2f){400, 300}); // Centre initial

    // Boucle principale
    while (sfRenderWindow_isOpen(game.window)) {
        sfEvent event;
        while (sfRenderWindow_pollEvent(game.window, &event)) {
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(game.window);
        }

        // Exemple de déclenchement de la secousse
        if (sfKeyboard_isKeyPressed(sfKeySpace)) {
            start_shake(&game, 0.5f, 10.0f); // Démarrer la secousse pendant 0.5 seconde avec une intensité de 10
        }

        // Mettre à jour la secousse
        float delta_time = 0.016f; // Supposons un FPS de 60
        update_shake(&game, delta_time);

        // Appliquer la vue et dessiner
        sfRenderWindow_setView(game.window, game.view);
        sfRenderWindow_clear(game.window, sfBlack);
        // Dessinez vos objets ici
        sfRenderWindow_display(game.window);
    }

    // Libération des ressources
    sfView_destroy(game.view);
    sfRenderWindow_destroy(game.window);
    return 0;
}