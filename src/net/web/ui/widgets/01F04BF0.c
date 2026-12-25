/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    s32 id;
    s32 value;
} Slot_1F04BF0;

typedef struct {
    u8 pad0[0x480];
    Slot_1F04BF0 slots[32];
    s32 f580;
    s32 f584;
    s32 f588;
    s32 f58C;
} Table_1F04BF0;

/* Marks all 32 slots free (id -1) and resets the table's counters. */
void func_01F04BF0(Table_1F04BF0 *t)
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
