/* Not matching yet: SIZE ours 332 / disc 320 (tools/try_func.py func_01EE5FB8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-strength-reduce */
#include "common.h"

typedef struct {
    u8 pad0[0x264];
    s32 f264;
} Slot;

typedef struct {
    Slot slots[11];
    s32 count;
    s8 used[11];
} Table;

/* Copies the record into the first unused slot of the table, keeping the slot's last word, and returns the slot. */
void func_01EE5FB8(u8 *owner, Slot *source, Slot **out) {
    Table *table = (Table *)(owner + 0x1A9C);
    s32 i;

    for (i = 0; i < 11; i++) {
        if (table->used[i] == 0) {
            Slot *slot = &table->slots[i];
            s32 keep[1];

            keep[0] = slot->f264;
            table->slots[i] = *source;
            *out = &table->slots[i];
            table->slots[i].f264 = keep[0];
            table->used[i] = 1;
            table->count++;
            break;
        }
    }
}
