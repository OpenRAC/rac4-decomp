#include "common.h"
#include "names/game.h"
#include "names/levels.h"
typedef struct S { char _p0[0x14]; s16 life_timer; } S;
typedef struct O { char _p0[0x20]; u8 state; char _p21[2]; u8 alpha; char _p24[0xAC - 0x24]; S *pvars; } O;
extern s32 timer_tick_short(void *);
extern void moby_delete(O *);
extern void moby_set_state(O *, s32, s32);
extern void debris_piece_move(O *);
/* Updates a debris piece: moves it, fades it in the last frames of its life and deletes it when
   the lifetime ends. */
void debris_piece_update(O *moby) {
    S *pvars = moby->pvars;
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        debris_piece_move(moby);
        if (timer_tick_short((char *)pvars + 0x16) != 0) {
            moby->alpha = (s32)((f32)pvars->life_timer / 15.0f * 127.0f);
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
