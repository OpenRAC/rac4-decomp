#include "common.h"

typedef struct Prof {
    u8 pad0[0x10];
    s32 profile;
    u8 pad14[0x218 - 0x14];
    s32 time;
} Prof;

typedef struct Row {
    s32 v[6];
} Row;

typedef struct Slot {
    s32 id;
    s32 time;
} Slot;

extern Prof D_001721E0;
extern Row D_00222ED0[];
extern Slot D_003CEDD0[];

/* Returns the first of six entries that is still zero and was not returned in the last 2000
   ticks, and remembers it in an eight-slot list. Returns -1 when there is none. */
s32 func_00427490(void)
{
    s32 *values = D_00222ED0[D_001721E0.profile].v;
    s32 entry;
    s32 slot;

    for (entry = 0; entry < 6; entry++) {
        if (values[entry] != 0) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            if (D_003CEDD0[slot].id == entry) {
                if (D_001721E0.time - 2000 < D_003CEDD0[slot].time) {
                    break;
                }
                D_003CEDD0[slot].id = -1;
            }
        }
        if (slot < 8) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            if (D_003CEDD0[slot].id == -1) {
                D_003CEDD0[slot].id = entry;
                D_003CEDD0[slot].time = D_001721E0.time;
                break;
            }
        }
        return entry;
    }
    return -1;
}
