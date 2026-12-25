#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006CD6E0 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */

extern long timer_get_ticks(void);
extern long func_0012FEB0(long, long);
s32 func_L00_00771028(u8 *);
/* Times out a pending ignore list request after 15001 ticks, clears its flag and sends it again;
   returns 0 when that happens. */
s32 mp_ignore_retry(u8 *ignore) {
    s32 ok = 1;
    if (ignore[0] != 0) {
        if (ignore[8] != 0) {
            if (((s32) func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *) (ignore + 0xC)) >= 0x3A99) {
                ignore[8] = 0;
                ok = 0;
                func_L00_00771028(ignore);
            }
        }
    }
    return ok;
}
long timer_get_ticks(void);
long func_0012FEB0(long, long);
