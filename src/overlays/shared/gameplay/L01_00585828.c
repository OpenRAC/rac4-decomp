#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_00702608(s32, s32);
extern void *func_006C1008(s32);
extern s32 func_L00_005DC7F8(s32, s32);
extern s32 func_L00_005DC880(s32, s32);
extern void func_L01_006C1388(u8 *arg0);
extern void reward_items_grant(u8 *p);

typedef struct {
    s32 f0;
    u8 pad4[8];
    s32 fC;
    u8 pad10[2];
    u16 f12;
    u8 pad14[4];
    s32 f18;
    u8 pad1C[5];
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 pad26[0x10];
    s16 f36;
} Type2;

extern Type2 D_171B40;
extern u8 D_1F87F0[];
extern s32 current_level;
s32 current_mission = 0;

// Bumps the counter for the entry's kind, updates the bit mask and the time word, then folds two counters into the table.
void func_L01_00585828(void) {
    u8 *s;
    s32 v;
    s32 n;

    s = (u8 *)func_006C1008(func_L00_00702608(current_level, current_mission));
    if (D_1F87F0[current_mission * 12 + ((current_level - 1) % 20) * 0x304 + 9] == 0) {
        v = *(s32 *)(s + 0x24);
        if (v == 1) {
            D_171B40.f21++;
        } else if (v == 2) {
            D_171B40.f22++;
        } else if (v == 3) {
            D_171B40.f23++;
        } else if (v == 4) {
            D_171B40.f24++;
        } else if (v == 5) {
            D_171B40.f25++;
        }
        if (D_171B40.f36 < *(s32 *)(s + 0x28)) {
            D_171B40.f12 = *(s32 *)(s + 0x28);
            D_171B40.f36 = (u16)*(s32 *)(s + 0x28);
            D_171B40.f18 |= 1 << *(s32 *)(s + 0x28);
        }
        func_L01_006C1388(s + 0x31);
        reward_items_grant(s + 0x58);
    }
    n = func_L00_005DC7F8(current_level, current_mission);
    if (n != 0) {
        D_171B40.fC += n;
    }
    n = func_L00_005DC880(current_level, current_mission);
    if (n != 0) {
        D_171B40.f0 += n;
    }
}
