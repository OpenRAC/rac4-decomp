/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct {
    s32 id;
    s32 value;
} WebPluginSlot;

typedef struct {
    u8 pad0[0x480];
    WebPluginSlot slots[32];
    s32 f580;
    s32 f584;
    s32 f588;
    s32 f58C;
} WebPlugin;

/* Marks all 32 slots free (id -1) and resets the table's counters. */
void web_plugin_clear_slots(WebPlugin *t)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        t->slots[i].value = 0;
        t->slots[i].id = -1;
    }
    t->f588 = -1;
    t->f58C = 0;
    t->f580 = 0;
    t->f584 = 0;
}
