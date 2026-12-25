#include "common.h"
#include "names/game.h"

extern s32 timer_tick(void *);
extern void moby_delete(void *);
extern void moby_set_state(void *, s32, s32);
extern void func_L01_00452E10(void *);
extern void func_L01_00453100(void *);
extern void func_L01_00453608(void *);

/* Per-frame update of a shockwave moby: for 60 ticks it advances along the ground, hits nearby
   objects and sprays sparks, then it is removed. */
void func_L01_00452D40(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (vars != NULL && *(s32 *)(vars + 0x10) != 0) {
        switch (moby[0x20]) {
        case 0: {
            s32 first;
            u8 flags = moby[0xBE];
            if ((flags ^ 1) & 1) {
                first = 1;
                moby[0xBE] = flags | 1;
            } else {
                first = 0;
            }
            if (first != 0) {
                *(s32 *)(vars + 0x14) = 0x3C;
            }
            func_L01_00452E10(moby);
            func_L01_00453608(moby);
            func_L01_00453100(moby);
            if (timer_tick(vars + 0x14) != 0) {
                moby_set_state(moby, 1, -1);
            }
            break;
        }
        case 1:
            moby_delete(moby);
            break;
        }
    }
}
