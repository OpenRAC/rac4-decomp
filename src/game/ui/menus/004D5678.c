#include "common.h"

extern void func_00497980(s32 arg0);
extern s32 func_004D5608(void *arg0);
extern s32 func_004E7000(s32 *arg0, s32 arg1, s32 arg2);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Type1;

typedef struct {
    u8 pad0[8];
    Type1 *f8;
    u8 padC[0xC];
} Type4;

typedef struct {
    u8 pad0[0x34];
    Type4 *f34;
    u8 pad38[0x1C];
    s32 f54;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x13A8];
    u8 f13B0;
    u8 f13B1;
} Type3;

extern Type3 D_31B9B8;
extern Type2 D_31CCC4;

s32 D_0021FBB0 = 0;
s32 D_0021FBB4 = 0;

static inline Type4 *get_selected(Type2 *list) {
    if (list->f54 < 0) {
        return 0;
    }
    return &list->f34[list->f54];
}

/* When accepted, buys or selects the highlighted shop entry and plays a sound that depends on
   its type and on whether the selection of that extra changes. */
void func_004D5678(s32 accepted) {
    Type1 *entry;
    s32 selected_id;

    if (accepted == 0) {
        return;
    }
    entry = get_selected(&D_31CCC4)->f8;
    if (func_004D5608(entry) == 0) {
        D_31B9B8.f13B1 = 1;
        D_31B9B8.f13B0 = 1;
    }
    func_004E7000((s32 *)entry, 0, 0);
    D_31B9B8.f4 |= 5;
    if (entry->f0 == 0xA || entry->f0 == 0xB) {
        selected_id = (entry->f0 == 0xB) ? D_0021FBB4 : D_0021FBB0;
        if (selected_id != entry->f4) {
            if (entry->f0 == 0xB) {
                D_0021FBB4 = entry->f4;
            } else if (entry->f0 == 0xA) {
                D_0021FBB0 = entry->f4;
            }
            if (entry->f8 > 0) {
                func_00497980(0x21);
            } else {
                func_00497980(0x16);
            }
        } else {
            func_00497980(4);
        }
    } else if (entry->f0 == 8) {
        func_00497980(0x3A);
    } else if (entry->f0 == 9) {
        func_00497980(0x39);
    }
}
