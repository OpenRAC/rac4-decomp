#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
typedef struct Q { char _p[0x2DD]; u8 f2DD; char _q; u8 f2DF; s32 f2E0; } Q;
typedef struct E { char _p[0xAC]; Q *fAC; char _q[0xBC - 0xB0]; s16 fBC; char _r[0x100 - 0xBE]; } E;
extern E *moby_array;
extern E *D_00222D30;
extern s32 rand_below(s32);
extern void func_L01_004CF658(void *, s32);
/* Unless some class 0x2075 moby is not ready, picks a random eligible one of them and runs
   func_L01_004CF658 on it. Returns 1 when one was picked. */
s32 func_L01_004CF7A8(void) {
    E *candidates[16];
    E *p;
    s32 count = 0;
    s32 result = 0;
    s32 all_ready = 1;
    for (p = moby_array; p != D_00222D30; p++) {
        if (p->fBC == 0x2075) {
            Q *pvars = p->fAC;
            if (pvars->f2E0 == 0) {
                all_ready = 0;
                break;
            }
            if (pvars->f2DF == 0 && pvars->f2DD != 0) {
                candidates[count++] = p;
            }
        }
    }
    if (!all_ready) return 0;
    if (count != 0) {
        func_L01_004CF658(candidates[rand_below(count)], 0);
        result = 1;
    }
    return result;
}
