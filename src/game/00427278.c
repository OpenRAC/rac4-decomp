#include "common.h"

typedef struct Prof {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0x218 - 0x14];
    s32 x218;
} Prof;

typedef struct Row {
    s32 v[6];
} Row;

typedef struct Slot {
    s32 id;
    s32 time;
} Slot;

extern Prof D_00172160;
extern Row D_00222DD0[];
extern Slot D_003CEDD0[];

s32 func_00427278(void) {
    s32 *p = D_00222DD0[D_00172160.x10].v;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        if (p[i] != 0) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            if (D_003CEDD0[j].id == i) {
                if (D_00172160.x218 - 2000 < D_003CEDD0[j].time) {
                    break;
                }
                D_003CEDD0[j].id = -1;
            }
        }
        if (j < 8) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            if (D_003CEDD0[j].id == -1) {
                D_003CEDD0[j].id = i;
                D_003CEDD0[j].time = D_00172160.x218;
                break;
            }
        }
        return i;
    }
    return -1;
}
