/*
** EPITECH PROJECT, 2025
** init
** File description:
** structures and prototypes for Wolf3D (Backrooms)
*/

#include "game.h"

static void add_node_at_end(narrative_event_t **head,
    narrative_event_t *new_node)
{
    narrative_event_t *temp = *head;

    if (*head == NULL) {
        *head = new_node;
        return;
    }
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = new_node;
}

static void first_quest(game_t *game)
{
    game->narrative.quest = malloc(sizeof(narrative_event_t));
    game->narrative.quest->type = GO_TO_THE_ELEVATOR;
    game->narrative.quest->data = (int[2]){0, 0};
    game->narrative.quest->is_event_finished = is_event_1_is_finished;
    game->narrative.quest->next = NULL;
}

static void second_quest(game_t *game)
{
    narrative_event_t *quest = malloc(sizeof(narrative_event_t));

    quest->type = INSPECT_THE_ELEVATOR;
    quest->data = NULL;
    quest->is_event_finished = is_event_2_is_finished;
    quest->next = NULL;
    add_node_at_end(&game->narrative.quest, quest);
}

static void third_quest(game_t *game)
{
    narrative_event_t *quest = malloc(sizeof(narrative_event_t));

    quest->type = FIND_THE_BOOK;
    quest->data = NULL;
    quest->is_event_finished = is_event_3_is_finished;
    quest->next = NULL;
    add_node_at_end(&game->narrative.quest, quest);
}

static void fourth_quest(game_t *game)
{
    narrative_event_t *quest = malloc(sizeof(narrative_event_t));

    quest->type = GET_BACK_TO_THE_ELEVATOR;
    quest->data = NULL;
    quest->is_event_finished = is_event_4_is_finished;
    quest->next = NULL;
    add_node_at_end(&game->narrative.quest, quest);
}

static void fifth_quest(game_t *game)
{
    narrative_event_t *quest = malloc(sizeof(narrative_event_t));

    quest->type = FIND_THE_ENGRENAGE;
    quest->data = NULL;
    quest->is_event_finished = is_event_5_is_finished;
    quest->next = NULL;
    add_node_at_end(&game->narrative.quest, quest);
}

static void sixth_quest(game_t *game)
{
    narrative_event_t *quest = malloc(sizeof(narrative_event_t));

    quest->type = FIND_THE_ENGRENAGE_POOL;
    quest->data = NULL;
    quest->is_event_finished = is_event_6_is_finished;
    quest->next = NULL;
    add_node_at_end(&game->narrative.quest, quest);
}

static void seventh_quest(game_t *game)
{
    narrative_event_t *quest = malloc(sizeof(narrative_event_t));

    quest->type = FIND_THE_ENGRENAGE_POOL;
    quest->data = NULL;
    quest->is_event_finished = is_event_7_is_finished;
    quest->next = NULL;
    add_node_at_end(&game->narrative.quest, quest);
}

void add_quest_to_narrative(game_t *game, int quest_id)
{
    switch (quest_id) {
    case -1:
        first_quest(game);
        break;
    case 0:
        second_quest(game);
        break;
    case 1:
        third_quest(game);
        break;
    case 2:
        fourth_quest(game);
        break;
    case 3:
        fifth_quest(game);
        break;
    case 4:
        sixth_quest(game);
        break;
    case 5:
        seventh_quest(game);
        break;
    }
}

static void update_obj_label(game_t *game)
{
    if (game->narrative.chapter == 0) {
        game->narrative.current_chapter = strdup("THE HOTEL");
        game->narrative.objectif = strdup("GO TO THE ELEVATOR");
    }
    if (game->narrative.chapter < 5) {
        game->narrative.current_chapter = strdup("The Backrooms.");
        if (game->narrative.chapter == 1)
            game->narrative.objectif = strdup("Inspect the elevator");
        if (game->narrative.chapter == 2)
            game->narrative.objectif = strdup("Find the book");
        if (game->narrative.chapter == 3)
            game->narrative.objectif = strdup("Get back to the elevator");
        if (game->narrative.chapter == 4)
            game->narrative.objectif = strdup("Find the engrenage");
    }
    if (game->narrative.chapter >= 5) {
        game->narrative.current_chapter = strdup("The Pool Rooms.");
        if (game->narrative.chapter == 5) {
            create_all_thung(game);
            game->narrative.objectif = strdup("Kill 20 Thung Thung Sahur");
        }
    }
}

void init_narrative_manager(game_t *game)
{
    game->events_manager = NULL;
    game->narrative.quest = NULL;
    game->narrative.objectif = malloc(sizeof(char) * 64);
    update_obj_label(game);
    for (int i = game->narrative.chapter - 1; i < MAX_QUESTS; i++) {
        add_quest_to_narrative(game, i);
    }
}
