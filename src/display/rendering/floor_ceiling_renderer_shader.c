/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Functions for rendering floor and ceiling with shader
*/

#include "game.h"

void init_floor_ceiling_shader(game_t *game)
{
    game->floor_ceiling_shader =
    sfShader_createFromFile(NULL, NULL, "./assets/shaders/floor_ceiling.frag");
    game->floor_ceiling_rect = sfRectangleShape_create();
    update_floor_ceiling_rect(game);
}

void update_floor_ceiling_rect(game_t *game)
{
    sfRectangleShape_setSize(game->floor_ceiling_rect,
        (sfVector2f){game->game_variable.size_window.x,
            game->game_variable.size_window.y});
    sfRectangleShape_setPosition(game->floor_ceiling_rect, (sfVector2f){0, 0});
}

static sfTexture *get_floor_texture(game_t *game)
{
    sfTexture *floor_texture = get_floor_tex_from_lev(game);

    if (game->level == REAL_WORLD)
        floor_texture = game->all_text.hotel_floor;
    return floor_texture;
}

static sfTexture *get_ceiling_texture(game_t *game)
{
    return get_ceil_text_from_lev(game);
}

static void set_texture_uniforms(game_t *game, sfTexture *floor_texture,
    sfTexture *ceiling_texture)
{
    sfVector2u floor_tex_size;
    sfVector2u ceiling_tex_size;

    sfShader_setTextureUniform(game->floor_ceiling_shader, "floorTexture",
        floor_texture);
    sfShader_setTextureUniform(game->floor_ceiling_shader, "ceilingTexture",
        ceiling_texture);
    floor_tex_size = sfTexture_getSize(floor_texture);
    ceiling_tex_size = sfTexture_getSize(ceiling_texture);
    sfShader_setVec2Uniform(game->floor_ceiling_shader, "floorTexSize",
        (sfGlslVec2){floor_tex_size.x, floor_tex_size.y});
    sfShader_setVec2Uniform(game->floor_ceiling_shader, "ceilingTexSize",
        (sfGlslVec2){ceiling_tex_size.x, ceiling_tex_size.y});
    sfShader_setFloatUniform(game->floor_ceiling_shader, "textureScale", 1.0f);
}

static void set_view_uniforms(game_t *game)
{
    sfShader_setVec2Uniform(game->floor_ceiling_shader, "screenSize",
        (sfGlslVec2){game->game_variable.size_window.x,
            game->game_variable.size_window.y});
    sfShader_setVec2Uniform(game->floor_ceiling_shader, "playerPos",
        (sfGlslVec2){game->player->x, game->player->y});
    sfShader_setFloatUniform(game->floor_ceiling_shader, "playerAngle",
        game->player->angle);
    sfShader_setFloatUniform(game->floor_ceiling_shader, "fov", FOV);
}

void draw_floor_and_ceiling_shader(sfRenderWindow *window, game_t *game)
{
    sfTexture *floor_texture = get_floor_texture(game);
    sfTexture *ceiling_texture = get_ceiling_texture(game);
    sfRenderStates states;

    update_floor_ceiling_rect(game);
    set_texture_uniforms(game, floor_texture, ceiling_texture);
    set_view_uniforms(game);
    states.blendMode = sfBlendAlpha;
    states.transform = sfTransform_Identity;
    states.texture = NULL;
    states.shader = game->floor_ceiling_shader;
    sfRenderWindow_drawRectangleShape(window,
        game->floor_ceiling_rect, &states);
}
