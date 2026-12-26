#include "common.h"
#include "names/levels.h"

// Store compare in slot 0 or 1 of +0x30 (chosen by +0x1C); with no choice (-1) store it in both.

typedef struct PriorityQueue {
    s32 compare;
    char _p4[0xC - 0x4];
} PriorityQueue;

typedef struct GameList {
    char _p0[0x1C];
    s32 front_index;
    char _p20[0x30 - 0x20];
    PriorityQueue queues[2];
} GameList;

void mp_game_list_set_compare(GameList *list, s32 compare) {
    s32 back_index = 0;

    if (list->front_index == -1) {
        list->queues[1].compare = compare;
    } else {
        back_index = list->front_index == 0;
    }
    list->queues[back_index].compare = compare;
}
