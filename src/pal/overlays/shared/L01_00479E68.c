#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x204];
    s32 f218;
} Game;

typedef struct {
    s32 id;
    s32 time;
} Slot;

extern Game D_001721E0;
extern s32 D_0039D140[][6];
extern Slot D_003A9C78[];

s32 func_L01_00479E68(void) {
    s32 *row;
    s32 i;
    s32 j;

    row = D_0039D140[D_001721E0.f10];
    for (i = 0; i < 6; i++) {
        if (row[i] == 0) {
            for (j = 0; j < 8; j++) {
                if (D_003A9C78[j].id == i) {
                    if (D_001721E0.f218 - 2000 < D_003A9C78[j].time) {
                        break;
                    }
                    D_003A9C78[j].id = -1;
                }
            }
            if (j >= 8) {
                for (j = 0; j < 8; j++) {
                    if (D_003A9C78[j].id == -1) {
                        D_003A9C78[j].id = i;
                        D_003A9C78[j].time = D_001721E0.f218;
                        break;
                    }
                }
                return i;
            }
        }
    }
    return -1;
}
