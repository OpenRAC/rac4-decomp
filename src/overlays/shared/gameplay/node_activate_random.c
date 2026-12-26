#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct NodeVars { char _p[0x2DD]; u8 f2DD; char _q; u8 f2DF; s32 f2E0; } NodeVars;
typedef struct Moby { char _p[0xAC]; NodeVars *fAC; char _q[0xBC - 0xB0]; s16 class_id; char _r[0x100 - 0xBE]; } Moby;
extern Moby *moby_array;
extern Moby *moby_array_scan_end;
extern s32 rand_below(s32);
extern void node_set_hidden(void *, s32);
/* Unless some class 0x2075 moby is not ready, picks a random eligible one of them and runs
   `node_set_hidden` on it. Returns 1 when one was picked. */
s32 node_activate_random(void) {
    Moby *candidates[16];
    Moby *p;
    s32 count = 0;
    s32 result = 0;
    s32 all_ready = 1;
    for (p = moby_array; p != moby_array_scan_end; p++) {
        if (p->class_id == 0x2075) {
            NodeVars *pvars = p->fAC;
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
        node_set_hidden(candidates[rand_below(count)], 0);
        result = 1;
    }
    return result;
}
