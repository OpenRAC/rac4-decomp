#include "common.h"

typedef struct Stats {
    s32 x0;
    s32 x4;
    s32 x8;
} Stats;

typedef struct Rec {
    u8 pad0[0x20];
    s32 x20;
    s32 x24;
    u8 x28[1];
} Rec;

extern Stats D_00171B40;
extern Rec *func_006C1038(s32 record);
extern void func_L01_006C1388(u8 *p);

void func_L01_0064FD68(s32 arg0) {
    Rec *r = func_006C1038(arg0);
    func_L01_006C1388(r->x28);
    if (r->x24 != 0) {
        D_00171B40.x0 += (s32)(r->x24 * 0.01f) * 100;
    }
    if (r->x20 != 0) {
        D_00171B40.x8 += r->x20;
    }
}
