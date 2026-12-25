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

/* Grants a reward record: its items, its amount rounded down to hundreds and its second amount
   added to the saved totals. */
void func_L01_0064FD68(s32 reward_id) {
    Rec *reward = func_006C1038(reward_id);
    func_L01_006C1388(reward->x28);
    if (reward->x24 != 0) {
        D_00171B40.x0 += (s32)(reward->x24 * 0.01f) * 100;
    }
    if (reward->x20 != 0) {
        D_00171B40.x8 += reward->x20;
    }
}
