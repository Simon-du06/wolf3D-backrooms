/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** contain all function requested in bootstrap, we'll split it later
*/

#include "game.h"

sfShader *load_flashlight_shader(void)
{
    sfShader *shader = sfShader_createFromFile(NULL, NULL,
        "./assets/shaders/flashlight.frag");

    if (!shader) {
        printf("Failed to load flashlight shader\n");
        return NULL;
    }
    return shader;
}

sfVertexArray *create_flashlight(sfVector2f pos, sfVector2u size,
    sfColor color)
{
    sfVertexArray *flashlight = sfVertexArray_create();
    sfVertex v1 = {.position = {pos.x, pos.y}, .color = color};
    sfVertex v2 = {.position = {pos.x + size.x, pos.y}, .color = color};
    sfVertex v3 = {
        .position = {pos.x + size.x, pos.y + size.y}, .color = color};
    sfVertex v4 = {.position = {pos.x, pos.y + size.y}, .color = color};

    sfVertexArray_setPrimitiveType(flashlight, sfQuads);
    sfVertexArray_append(flashlight, v1);
    sfVertexArray_append(flashlight, v2);
    sfVertexArray_append(flashlight, v3);
    sfVertexArray_append(flashlight, v4);
    return flashlight;
}

void update_flashlight(game_t *game)
{
    game->settings.flashlight_on = !game->settings.flashlight_on;
}

static sfVertexArray *prepare_flashlight(game_t *game)
{
    sfVector2f pos = {0, 0};
    sfVector2u size = game->game_variable.size_window;
    sfColor color = {255, 255, 255, 255};
    sfVertexArray *flashlight = create_flashlight(pos, size, color);
    sfVector2f resolution = {
        game->game_variable.size_window.x,
        game->game_variable.size_window.y
    };

    sfShader_setVec2Uniform(game->flashlightShader, "iResolution", resolution);
    sfShader_setFloatUniform(game->flashlightShader, "is_on",
        game->settings.flashlight_on);
    sfShader_setFloatUniform(game->flashlightShader, "iTime",
        sfClock_getElapsedTime(
            game->game_variable.flashlight_clock).microseconds / 5000000.0f);
    sfShader_setIntUniform(game->flashlightShader,
        "life", game->game_variable.health);
    return flashlight;
}

void draw_flashlight(game_t *game)
{
    sfRenderStates state = {
        .blendMode = sfBlendMultiply,
        .transform = sfTransform_Identity,
        .texture = NULL,
        .shader = game->flashlightShader
    };
    sfVertexArray *flashlight;

    flashlight = prepare_flashlight(game);
    sfRenderWindow_drawVertexArray(game->game_variable.window,
        flashlight, &state);
    sfVertexArray_destroy(flashlight);
}
