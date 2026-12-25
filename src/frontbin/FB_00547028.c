#include "common.h"

typedef struct {
    u8 pad0[0x10];
    f32 rate[4];
} RewardRow;

typedef struct {
    f32 unk0;
    f32 bonus;
    u8 pad8[8];
} RewardBonus;

extern s32 D_0021EDC4;
extern RewardBonus D_003DDF28[];
extern RewardRow *func_005479F8(s32, s32);
extern s32 func_0045C1D0(void);

/* Returns count times the table rate for this type, level and mode, with a per-level bonus from
   level 10 when func_0045C1D0 says so. When D_0021EDC4 is 1, modes 0 and 1 use the rates 2 and
   3. */
f32 func_FB_00547028(s32 type, s32 level, s32 mode, s32 count)
{
    f32 reward;

    if (D_0021EDC4 == 1) {
        if (mode == 0) {
            mode = 2;
        } else if (mode == 1) {
            mode = 3;
        }
    }
    reward = func_005479F8(type, level)->rate[mode] * (f32)count;
    if (func_0045C1D0() != 0 && level >= 10) {
        reward += (f32)(level - 9) * D_003DDF28[type].bonus;
    }
    return reward;
}
