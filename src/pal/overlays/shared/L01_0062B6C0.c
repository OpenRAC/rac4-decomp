#include "common.h"

typedef struct Ent {
    u8 pad0[0xA];
    s16 xA;
    u8 padC[0x10];
    s32 x1C;
    u8 pad20[0x60];
} Ent;

extern Ent D_001D2540[];

s32 func_L01_0062B6C0(s32 id, s32 owner) {
    s32 found;
    s32 i;

    found = 0;
    for (i = 0; i < 0x34; i++) {
        Ent *e = &D_001D2540[i];
        if (owner == 0 || owner == e->x1C) {
            if (id == e->xA) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
