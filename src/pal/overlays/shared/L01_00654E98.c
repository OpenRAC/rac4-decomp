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

extern Stats D_00171BC0;
extern Rec *func_0054BF18(s32 record);
extern void func_L01_006C6AD0(u8 *p);

void func_L01_00654E98(s32 arg0) {
    Rec *r = func_0054BF18(arg0);
    func_L01_006C6AD0(r->x28);
    if (r->x24 != 0) {
        D_00171BC0.x0 += (s32)(r->x24 * 0.01f) * 100;
    }
    if (r->x20 != 0) {
        D_00171BC0.x8 += r->x20;
    }
}
