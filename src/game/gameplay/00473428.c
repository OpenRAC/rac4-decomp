#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f00;
    f32 f04[0x14];
} Type1;

extern void fill_words(void *, s32, s32);
extern Type1 D_26FF38[];

static inline s32 find_or_alloc(s32 key) {
    s32 empty;
    s32 i;
    Type1 *entry;

    empty = -1;
    for (i = 0; i < 3; i++) {
        if (D_26FF38[i].f00 == key) {
            return i;
        }
        if (D_26FF38[i].f00 == 0) {
            empty = i;
        }
    }
    if (empty >= 0) {
        entry = &D_26FF38[empty];
        fill_words(entry, 0, sizeof(Type1));
        entry->f00 = key;
        return empty;
    }
    return -1;
}

/* Adds farg to weapon arg1's share in the credit record of key arg0, reusing record arg2 or
   allocating one of three. Returns the record index, or -1 when full. */
s32 func_00473428(s32 key, s32 weapon, f32 amount, s32 record) {
    s32 slot;

    if (weapon < 0 || weapon >= 0x14) {
        return record;
    }
    slot = -1;
    if (record != -1 && D_26FF38[record].f00 == key) {
        slot = record;
    } else {
        slot = find_or_alloc(key);
        if (slot == -1) {
            return -1;
        }
    }
    D_26FF38[slot].f04[weapon] += amount;
    return slot;
}
