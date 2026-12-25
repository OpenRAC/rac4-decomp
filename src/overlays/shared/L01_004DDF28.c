#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"
extern void func_L00_005B0038(void *, void *, void *);
extern s32 func_L01_004DDFC8(void *);
extern void func_L01_004DE058(void *);
extern s32 func_L01_00585BB0(void *);
extern s32 func_L01_00585D40(void);
extern void func_L01_00591BD8(void *, s32, s32);
extern void func_L01_004DE318(void *);
extern s32 game_state;
extern s32 draw_callbacks;

/* Per-frame update: unless the game state is 2 or the moby is being skipped, in state 1 runs its
   logic, moves to state 2 when func_L01_00585BB0 reports true, and queues its draw callback. */
void func_L01_004DDF28(void *moby) {
    if (game_state != 2 && func_L01_00585D40() == 0 && func_L01_004DDFC8(moby) == 0 &&
        *((u8 *)moby + 0x20) == 1) {
        func_L01_004DE058(moby);
        if (func_L01_00585BB0(moby) != 0) func_L01_00591BD8(moby, 2, -1);
        func_L00_005B0038(&draw_callbacks, func_L01_004DE318, moby);
    }
}
