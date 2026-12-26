#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 id;
    u8 flagged;
    s32 priority;
} RankedEntry;

typedef struct {
    u8 changed;
    s32 count;
    s32 marked_count;
    RankedEntry entries[10];
    RankedEntry *ordered[10];
    RankedEntry *marked[10];
} RankedList;

extern RankedList ui_ranked_list;

/* Gives an entry a new priority and moves it to its place in the ordered list. */
void ui_ranked_list_set_priority(s32 idx, s32 priority) {
    RankedEntry *e = &ui_ranked_list.entries[idx];
    RankedEntry *o;
    s32 i;
    u8 active;
    s32 lower;
    s32 old;

    old = e->priority;
    active = e->flagged;
    if (priority == old) {
        return;
    }
    e->priority = priority;
    lower = priority < old;
    ui_ranked_list.changed = 1;
    for (i = 0; i < ui_ranked_list.count; i++) {
        if (ui_ranked_list.ordered[i] == e) {
            break;
        }
    }
    if (lower) {
        for (; i < ui_ranked_list.count - 1; i++) {
            o = ui_ranked_list.ordered[i + 1];
            if ((o->flagged && active && (o->priority < priority || (priority == o->priority && idx < o->id)))
                || (!o->flagged && !active && (o->priority < priority || (priority == o->priority && idx < o->id)))) {
                break;
            }
            if ((o->flagged && e->flagged) || (!o->flagged && !e->flagged)) {
                ui_ranked_list.ordered[i] = o;
                ui_ranked_list.ordered[i + 1] = e;
            }
        }
    } else {
        for (; i > 0; i--) {
            o = ui_ranked_list.ordered[i - 1];
            if ((o->flagged && active && (priority < o->priority || (priority == o->priority && o->id < idx)))
                || (!o->flagged && !active && (priority < o->priority || (priority == o->priority && o->id < idx)))) {
                break;
            }
            if ((o->flagged && e->flagged) || (!o->flagged && !e->flagged)) {
                ui_ranked_list.ordered[i] = o;
                ui_ranked_list.ordered[i - 1] = e;
            }
        }
    }
}
