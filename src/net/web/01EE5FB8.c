/* cflags: @ee296 -Os -G0 -mno-split-addresses @eeas */
#include "common.h"

typedef struct {
    s32 w[0x264 / 4];
    s32 f264;
} Slot;

typedef struct {
    Slot slots[11];
    s32 count;
    s8 used[11];
} Table;

typedef struct {
    u8 pad[0x1A9C];
    Table table;
} Owner;

/* The last word of a slot. */
static __inline__ s32 *word_of(Slot *slot) {
    return &slot->f264;
}

/* Copies the record into the first unused slot of the table, keeping the slot's last word, and hands out the slot's address. */
void func_01EE5FB8(Owner *owner, Slot *source, s32 *out) {
    Table *table = &owner->table;
    s32 i;

    for (i = 0; i < 11; i++) {
        if (table->used[i] == 0) {
            Slot *slot = &table->slots[i];
            s32 keep[2]; /* two words, as the frame shows; the second is not used */
            s32 *count;

            keep[0] = slot->f264;
            *slot = *source;
            *out = (s32)&table->slots[i];
            *word_of(&table->slots[i]) = keep[0];
            table->used[i] = 1;
            count = &table->count;
            (*count)++;
            return;
        }
    }
}
