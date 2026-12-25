#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_0067CEA0 (src/levels/39_multiplayer_menu/L39_0067CE08.c, GPL-3.0), the same code in both games. */

extern long timer_get_ticks(void);
extern long func_0012FEB0(long arg0, long arg1);
/* Returns the time in milliseconds: the timer value divided by 0x24000 ticks. */
s32 mp_milliseconds(void) {
    return func_0012FEB0(timer_get_ticks(), 0x24000);
}
s32 mp_milliseconds();
