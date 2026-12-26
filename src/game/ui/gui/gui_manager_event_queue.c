#include "common.h"
#include "names/game.h"

typedef struct Table {
    char pad0[0x14];
    s32 index;
} Table;

typedef struct Holder {
    char pad0[4];
    Table *table;
} Holder;

extern void *gui_page_event_queue(s32 v);

/* Calls gui page event queue on the manager's current page. */
void *gui_manager_event_queue(Holder *manager) {
    Table *t = manager->table;
    return gui_page_event_queue(*(s32 *)((u32)t + (t->index << 2)));
}
