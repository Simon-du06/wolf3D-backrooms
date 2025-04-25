// Déclaration des variables nécessaires
sfView *view;
float shake_intensity = 10.0f; // Intensité de la secousse
float shake_duration = 0.5f; // Durée de la secousse en secondes
float shake_time = 0.0f; // Temps écoulé depuis le début de la secousse
bool is_shaking = false; // Indicateur de secousse

// Fonction pour démarrer l'effet de secousse
void start_shake() {
    shake_time = 0.0f;
    is_shaking = true;
}

// Dans votre boucle de jeu
while (sfRenderWindow_isOpen(window)) {
    // Gestion des événements
    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        
        // Exemple de déclenchement de secousse
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeySpace) {
            start_shake();
        }
    }

    // Mise à jour de l'effet de secousse
    if (is_shaking) {
        shake_time += delta_time; // delta_time est le temps écoulé depuis la dernière frame

        if (shake_time < shake_duration) {
            // Calculer un décalage aléatoire pour la secousse
            float offset_x = (rand() % (int)(shake_intensity * 2)) - shake_intensity;
            float offset_y = (rand() % (int)(shake_intensity * 2)) - shake_intensity;

            // Appliquer le décalage à la vue
            sfVector2f offset = {offset_x, offset_y};
            sfView_move(view, offset);
        } else {
            // Réinitialiser la vue à sa position d'origine
            sfView_setCenter(view, original_center); // original_center est la position d'origine de la vue
            is_shaking = false; // Arrêter l'effet de secousse
        }
    }

    // Rendu
    sfRenderWindow_clear(window, sfBlack);
    sfRenderWindow_setView(window, view);
    // Dessinez vos objets ici
    sfRenderWindow_display(window);
}