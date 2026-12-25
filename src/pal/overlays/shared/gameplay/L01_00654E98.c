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

/* Grants a reward record: its items, its amount rounded down to hundreds and its second amount
   added to the saved totals. */
void func_L01_00654E98(s32 reward_id) {
    Rec *reward = func_0054BF18(reward_id);
    func_L01_006C6AD0(reward->x28);
    if (reward->x24 != 0) {
        D_00171BC0.x0 += (s32)(reward->x24 * 0.01f) * 100;
    }
    if (reward->x20 != 0) {
        D_00171BC0.x8 += reward->x20;
    }
}
