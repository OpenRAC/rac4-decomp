#include "common.h"
#include "names/game.h"
typedef struct S { char _p0[0x14]; s16 life_timer; } S;
typedef struct O { char _p0[0x20]; u8 f20; char _p21[2]; u8 f23; char _p24[0xAC - 0x24]; S *fAC; } O;
extern s32 timer_tick_short(void *);
extern void moby_delete(O *);
extern void moby_set_state(O *, s32, s32);
extern void func_L01_00463540(O *);
/* Updates a debris piece: moves it, fades it in the last frames of its life and deletes it when
   the lifetime ends. */
void func_L01_004636A8(O *moby) {
    S *pvars = moby->fAC;
    switch (moby->f20) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        func_L01_00463540(moby);
        if (timer_tick_short((char *)pvars + 0x16) != 0) {
            moby->f23 = (s32)((f32)pvars->life_timer / 15.0f * 127.0f);
        }
        if (timer_tick_short((char *)pvars + 0x14) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        moby_delete(moby);
        break;
    }
}
