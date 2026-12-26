#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { s32 type_id; void *handler; } Slot;
typedef struct { u8 pad[8]; Slot slot[3]; } Hash3;
u8 gui_handlers_float2_small_removed_marker = 0;

/* Looks key up in a 3-slot open-addressing table (key/value pairs at +8, probed at (i + key % 3) % 3 with i growing by 0x13D573): its value, or null at an empty slot or after 3 probes. A value equal to &`gui_handlers_float2_small_removed_marker` marks a removed slot and is skipped. */
void *gui_handlers_find_float2_small_level(Hash3 *table, u32 type_id) {
    s32 probes = 0;
    u32 m = 3;
    void *removed = &gui_handlers_float2_small_removed_marker;
    u32 i = 0;
    for (; probes < 3; probes++) {
        u32 j = (i + type_id % m) % m;
        void *handler = table->slot[j].handler;
        if (handler == 0) {
            return 0;
        }
        if (table->slot[j].type_id == type_id && handler != removed) {
            return handler;
        }
        i += 0x13D573;
    }
    return 0;
}
