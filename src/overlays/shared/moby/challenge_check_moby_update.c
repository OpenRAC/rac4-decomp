/* cflags:  */
/* C from the PAL source src/pal/overlays/l05_dark_cathedral/L05_004F0FD8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 func_L01_004D9120(void *);
extern s32 challenge_check_result(void *);
extern s32 func_L01_00585D40(void *);
extern s32 moby_set_state(void *, s32, s32);

/* Sets the moby up in state 0, and from state 1 moves to state 2 once `challenge_check_result` reports
   true; does nothing while func_L01_00585D40 is true. */
void challenge_check_moby_update(u8 *moby) {
    if (func_L01_00585D40(moby) == 0) {
        if (moby[0x20] == 0) {
            func_L01_004D9120(moby);
        }
        if (moby[0x20] == 1 && challenge_check_result(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
    }
}
