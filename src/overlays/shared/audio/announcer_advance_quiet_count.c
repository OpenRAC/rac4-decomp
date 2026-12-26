/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *announcer_moby;

/* Adds one to the active announcer's counter at pvar+8, which its comments use as time since the
   last remark (probably). Forgets the pointer if it is no longer a class 0x26C2 moby. */
void announcer_advance_quiet_count(void) {
    u8 *announcer = announcer_moby;
    if (announcer == 0) return;
    if (*(s16 *)(announcer + 0xBC) != 0x26C2) {
        announcer_moby = 0;
        return;
    }
    {
        s32 *vars = *(s32 **)(announcer + 0xAC);
        if (vars != 0) vars[2]++;
    }
}
