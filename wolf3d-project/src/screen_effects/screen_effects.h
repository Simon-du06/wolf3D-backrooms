#include <SFML/Graphics.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    sfView *view;
    float shake_duration; // Durée de l'effet de tremblement
    float shake_intensity; // Intensité du tremblement
    float elapsed_time; // Temps écoulé depuis le début du tremblement
    int is_shaking; // Indicateur si l'effet de tremblement est actif
} shake_effect_t;

void start_shake_effect(shake_effect_t *shake, float duration, float intensity) {
    shake->shake_duration = duration;
    shake->shake_intensity = intensity;
    shake->elapsed_time = 0;
    shake->is_shaking = 1;
}

void update_shake_effect(shake_effect_t *shake, sfRenderWindow *window) {
    if (shake->is_shaking) {
        shake->elapsed_time += 0.016f; // Supposons que chaque frame dure environ 16 ms

        if (shake->elapsed_time >= shake->shake_duration) {
            shake->is_shaking = 0; // Arrêtez le tremblement
            sfView_setCenter(shake->view, (sfVector2f){window_width / 2, window_height / 2}); // Réinitialisez la vue
            return;
        }

        // Calculer un décalage aléatoire pour le tremblement
        float offset_x = ((rand() % 100) / 100.0f * 2 - 1) * shake->shake_intensity; // Valeur entre -intensité et +intensité
        float offset_y = ((rand() % 100) / 100.0f * 2 - 1) * shake->shake_intensity;

        // Appliquer le décalage à la vue
        sfVector2f center = sfView_getCenter(shake->view);
        sfView_setCenter(shake->view, (sfVector2f){center.x + offset_x, center.y + offset_y});
    }
}

int main() {
    // Initialisation de SFML
    sfRenderWindow *window = sfRenderWindow_create(sfVideoMode(800, 600), "Shaking Screen Example", sfResize | sfClose, NULL);
    sfView *view = sfView_create();
    sfView_setSize(view, (sfVector2f){800, 600});
    sfView_setCenter(view, (sfVector2f){400, 300});

    shake_effect_t shake = {view, 0, 0, 0, 0};

    // Boucle principale
    while (sfRenderWindow_isOpen(window)) {
        sfEvent event;
        while (sfRenderWindow_pollEvent(window, &event)) {
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);
            // Déclencher l'effet de tremblement sur un événement spécifique
            if (event.type == sfEvtKeyPressed && event.key.code == sfKeySpace) {
                start_shake_effect(&shake, 1.0f, 10.0f); // 1 seconde de tremblement avec une intensité de 10
            }
        }

        // Mettre à jour l'effet de tremblement
        update_shake_effect(&shake, window);

        // Appliquer la vue à la fenêtre
        sfRenderWindow_setView(window, shake.view);

        // Rendu
        sfRenderWindow_clear(window, sfBlack);
        // Dessiner vos objets ici
        sfRenderWindow_display(window);
    }

    // Nettoyage
    sfView_destroy(view);
    sfRenderWindow_destroy(window);
    return 0;
}