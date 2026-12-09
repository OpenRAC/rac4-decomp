#include "common.h"

typedef struct {
    s32 f00;
    f32 f04[0x14];
} Type1;

extern void func_00453608(void *, s32, s32);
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
        func_00453608(entry, 0, sizeof(Type1));
        entry->f00 = key;
        return empty;
    }
    return -1;
}

/* Adds farg to entry arg2's slot arg1 in D_26FF38, finding or allocating an entry for arg0 if needed. */
s32 func_00473428(s32 arg0, s32 arg1, f32 farg, s32 arg2) {
    s32 slot;

    if (arg1 < 0 || arg1 >= 0x14) {
        return arg2;
    }
    slot = -1;
    if (arg2 != -1 && D_26FF38[arg2].f00 == arg0) {
        slot = arg2;
    } else {
        slot = find_or_alloc(arg0);
        if (slot == -1) {
            return -1;
        }
    }
    D_26FF38[slot].f04[arg1] += farg;
    return slot;
}
