#include <SFML/Graphics.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    sfRenderWindow *window;
    sfView *view;
    sfClock *shake_clock;
    int is_shaking;
    float shake_duration; // Durée de l'effet de shake
    float shake_intensity; // Intensité du shake
} game_t;

void start_shake(game_t *game, float duration, float intensity) {
    game->shake_duration = duration;
    game->shake_intensity = intensity;
    game->is_shaking = 1;
    sfClock_restart(game->shake_clock); // Redémarre le chronomètre
}

void update_shake(game_t *game) {
    if (game->is_shaking) {
        float elapsed = sfClock_getElapsedTime(game->shake_clock).microseconds / 1000000.0f;

        if (elapsed < game->shake_duration) {
            // Générer des décalages aléatoires
            float offset_x = ((rand() % 200) - 100) / 100.0f * game->shake_intensity; // Valeur entre -intensity et +intensity
            float offset_y = ((rand() % 200) - 100) / 100.0f * game->shake_intensity;

            // Appliquer le décalage à la vue
            sfVector2f position = sfView_getCenter(game->view);
            sfView_setCenter(game->view, (sfVector2f){position.x + offset_x, position.y + offset_y});
        } else {
            // Arrêter le shake
            game->is_shaking = 0;
            sfView_setCenter(game->view, (sfVector2f){game->window->size.x / 2, game->window->size.y / 2}); // Réinitialiser la vue
        }
    }
}

void render(game_t *game) {
    sfRenderWindow_clear(game->window, sfBlack);
    
    // Mettre à jour l'effet de shake
    update_shake(game);

    // Appliquer la vue
    sfRenderWindow_setView(game->window, game->view);

    // Dessiner vos éléments ici

    sfRenderWindow_display(game->window);
}

int main() {
    // Initialisation de SFML et de votre jeu
    srand(time(NULL)); // Initialiser le générateur de nombres aléatoires
    game_t game;
    game.window = sfRenderWindow_create((sfVideoMode){800, 600, 32}, "Shake Effect", sfResize | sfClose, NULL);
    game.view = sfView_create();
    game.shake_clock = sfClock_create();
    game.is_shaking = 0;

    // Boucle principale
    while (sfRenderWindow_isOpen(game.window)) {
        // Gérer les événements ici

        // Exemple de déclenchement du shake
        if (/* condition pour déclencher le shake */) {
            start_shake(&game, 0.5f, 10.0f); // Shake pendant 0.5 secondes avec une intensité de 10
        }

        render(&game);
    }

    // Nettoyage
    sfView_destroy(game.view);
    sfClock_destroy(game.shake_clock);
    sfRenderWindow_destroy(game.window);
    return 0;
}