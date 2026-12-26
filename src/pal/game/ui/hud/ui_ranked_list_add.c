#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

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

/* Adds entry entry_index to the ranked list if absent, inserting it by priority with flagged entries
   first. A nonzero flag also marks it and rebuilds the list of marked entries. */
void ui_ranked_list_add(s32 entry_index, s32 flag) {
    RankedEntry *entry = &ui_ranked_list.entries[entry_index];
    RankedEntry *other;
    s32 i;
    s32 k;
    s32 j;

    if (entry->id < 0) {
        entry->id = entry_index;
        for (i = 0; i < ui_ranked_list.count; i++) {
            other = ui_ranked_list.ordered[i];
            if ((other->flagged && flag && (entry->priority > other->priority || (entry->priority == other->priority && entry->id < other->id)))
                || (!other->flagged && !flag && (entry->priority > other->priority || (entry->priority == other->priority && entry->id < other->id)))
                || (!other->flagged && flag)) {
                break;
            }
        }
        for (k = ui_ranked_list.count; i < k; k--) {
            ui_ranked_list.ordered[k] = ui_ranked_list.ordered[k - 1];
        }
        ui_ranked_list.ordered[i] = entry;
        ui_ranked_list.changed = 1;
        ui_ranked_list.count++;
    }
    if (flag && !entry->flagged) {
        entry->flagged = 1;
        ui_ranked_list.marked_count = 0;
        for (j = 0; j < 10; j++) {
            other = &ui_ranked_list.entries[j];
            if (other->id >= 0 && other->flagged) {
                ui_ranked_list.marked[ui_ranked_list.marked_count++] = other;
            }
        }
        ui_ranked_list.changed = 1;
    }
}
