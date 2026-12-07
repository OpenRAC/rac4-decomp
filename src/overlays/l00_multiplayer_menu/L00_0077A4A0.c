#include "common.h"

/* C adapted from the PAL twin func_L00_0077F880 */

typedef struct Rec {
    u8 pad0[0x18];
    s32 x18;
    u8 pad1C[0x3BC - 0x1C];
    u8 x3BC;
    u8 pad3BD[3];
} Rec;

typedef struct Mgr {
    u8 pad0[0x120];
    u8 x120;
    u8 pad121[0x176 - 0x121];
    u8 x176;
    u8 pad177;
    s32 x178;
    s32 x17C;
    Rec *x180;
} Mgr;

typedef struct Glob {
    u8 pad0[0x64];
    Mgr *x64;
} Glob;

extern Glob *D_002233A4;
extern u8 D_00172436[];

void func_L00_0077A4A0(Rec *rec) {
    Mgr *m = D_002233A4->x64;

    if (m->x176 == 0) {
        return;
    }
    if (rec->x18 == 0) {
        if (m->x17C < m->x178) {
            m->x180[m->x17C++] = *rec;
        }
    }
    if (rec->x3BC != 0) {
        D_00172436[0] = 0;
        m->x120 = 0;
        m->x176 = 0;
    }
}
