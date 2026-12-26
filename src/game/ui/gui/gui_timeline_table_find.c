/* cflags: -O2 -G8 -fopt-stack -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

char gui_timeline_removed_marker = 0;

/* Looks up key in the 48-entry open-addressed table and returns its value, or null; removed
   entries are skipped. */
void *gui_timeline_table_find(void *table, u32 key) {
    u8 *keys = (u8 *)table + 8;
    s32 i;
    u32 step;
    u32 size;
    void *removed_marker;
    table = (u8 *)table + 12;
    i = 0;
    size = 48;
    removed_marker = &gui_timeline_removed_marker;
    step = 0;
    for (; i < 48; i++) {
        u32 offset = ((step + key % size) % size) << 3;
        void *value = *(void **)((u8 *)table + offset);
        if (value == NULL) {
            return NULL;
        }
        if (*(u32 *)(keys + offset) == key && value != removed_marker) {
            return value;
        }
        step += 0x13D573;
    }
    return NULL;
}
