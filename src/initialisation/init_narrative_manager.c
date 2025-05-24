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
    int quest_ids[7] = {-1, 0, 1, 2, 3, 4, 5};
    void (*quest_functions[7])(game_t *) = {first_quest, second_quest,
    third_quest, fourth_quest, fifth_quest, sixth_quest, seventh_quest};

    for (int i = 0; i < 7; i++) {
        if (quest_id == quest_ids[i]) {
            quest_functions[i](game);
            return;
        }
    }
}

void init_narrative_manager(game_t *game)
{
    game->events_manager = NULL;
    game->narrative.quest = NULL;
    game->narrative.objectif = malloc(sizeof(char) * 70);
    game->narrative.current_chapter = malloc(sizeof(char) * 70);
    strcpy(game->narrative.objectif, "\0");
    strcpy(game->narrative.current_chapter, "\0");
    update_obj_label(game);
    for (int i = game->narrative.chapter - 1; i < MAX_QUESTS; i++) {
        add_quest_to_narrative(game, i);
    }
}
