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
extern Row D_0039D140[];
extern Slot D_003A9C78[];

s32 func_L01_00478940(void) {
    s32 *p = D_0039D140[D_00172160.x10].v;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        if (p[i] != 0) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            if (D_003A9C78[j].id == i) {
                if (D_00172160.x218 - 2000 < D_003A9C78[j].time) {
                    break;
                }
                D_003A9C78[j].id = -1;
            }
        }
        if (j < 8) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            if (D_003A9C78[j].id == -1) {
                D_003A9C78[j].id = i;
                D_003A9C78[j].time = D_00172160.x218;
                break;
            }
        }
        return i;
    }
    return -1;
}
