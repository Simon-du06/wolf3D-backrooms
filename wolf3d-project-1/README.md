### Étapes pour créer un effet de "shaking screen"

1. **Créer une vue** : Assurez-vous que vous avez une vue (`sfView`) configurée pour votre fenêtre. Cela vous permettra de déplacer la vue sans affecter le reste du contenu à l'écran.

2. **Définir les paramètres de secousse** : Vous aurez besoin de définir des paramètres pour l'effet de secousse, comme l'intensité de la secousse, la durée de l'effet, et éventuellement la fréquence des secousses.

3. **Mettre à jour la vue** : Dans votre boucle de jeu, vous devez mettre à jour la position de la vue en fonction des paramètres de secousse. Cela peut être fait en ajoutant des offsets aléatoires à la position de la vue.

4. **Gérer l'événement** : Utilisez votre système d'événements pour déclencher l'effet de secousse. Cela peut être fait en créant un événement spécifique qui active l'effet de secousse.

### Exemple de code

Voici un exemple de code qui illustre comment vous pourriez implémenter cet effet :

```c
#include <SFML/Graphics.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    sfView *view;
    float shake_intensity; // Intensité de la secousse
    float shake_duration;   // Durée de la secousse
    float shake_time;       // Temps écoulé depuis le début de la secousse
    int is_shaking;         // Indicateur si l'effet de secousse est actif
} shake_effect_t;

void start_shake(shake_effect_t *shake, float intensity, float duration) {
    shake->shake_intensity = intensity;
    shake->shake_duration = duration;
    shake->shake_time = 0;
    shake->is_shaking = 1;
}

void update_shake(shake_effect_t *shake, sfRenderWindow *window) {
    if (shake->is_shaking) {
        shake->shake_time += 0.1f; // Incrémente le temps écoulé

        if (shake->shake_time >= shake->shake_duration) {
            shake->is_shaking = 0; // Arrête la secousse
            sfView_setCenter(shake->view, (sfVector2f){window_width / 2, window_height / 2}); // Réinitialise la vue
            return;
        }

        // Calcule des offsets aléatoires
        float offset_x = ((rand() % 200) - 100) / 100.0f * shake->shake_intensity;
        float offset_y = ((rand() % 200) - 100) / 100.0f * shake->shake_intensity;

        // Applique l'offset à la vue
        sfVector2f center = sfView_getCenter(shake->view);
        sfView_setCenter(shake->view, (sfVector2f){center.x + offset_x, center.y + offset_y});
    }
}

int main() {
    srand(time(NULL)); // Initialiser le générateur de nombres aléatoires

    sfRenderWindow *window = sfRenderWindow_create(sfVideoMode_getDesktopMode(), "Shaking Screen", sfResize | sfClose, NULL);
    sfView *view = sfView_create();
    sfView_setSize(view, (sfVector2f){800, 600});
    sfView_setCenter(view, (sfVector2f){400, 300});

    shake_effect_t shake = {view, 0, 0, 0, 0};

    while (sfRenderWindow_isOpen(window)) {
        sfEvent event;
        while (sfRenderWindow_pollEvent(window, &event)) {
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);
            // Déclencher la secousse avec une touche par exemple
            if (event.type == sfEvtKeyPressed && event.key.code == sfKeySpace) {
                start_shake(&shake, 10.0f, 0.5f); // Intensité et durée de la secousse
            }
        }

        update_shake(&shake, window);

        sfRenderWindow_clear(window, sfBlack);
        sfRenderWindow_setView(window, shake.view);
        // Dessiner vos éléments ici
        sfRenderWindow_display(window);
    }

    sfView_destroy(view);
    sfRenderWindow_destroy(window);
    return 0;
}
```

### Explication du code

- **Struct `shake_effect_t`** : Cette structure contient les informations nécessaires pour gérer l'effet de secousse, y compris l'intensité, la durée, et un indicateur pour savoir si l'effet est actif.
  
- **Fonction `start_shake`** : Cette fonction initialise les paramètres de secousse lorsque l'effet est déclenché.

- **Fonction `update_shake`** : Cette fonction est appelée à chaque itération de la boucle de jeu. Elle met à jour la position de la vue en ajoutant des offsets aléatoires, et vérifie si la durée de la secousse est écoulée.

- **Boucle principale** : Dans la boucle principale, nous gérons les événements et appelons `update_shake` pour appliquer l'effet de secousse.

### Conclusion

Cet exemple vous donne une base pour créer un effet de "shaking screen" en utilisant SFML et votre système d'événements. Vous pouvez ajuster les paramètres d'intensité et de durée pour obtenir l'effet souhaité.