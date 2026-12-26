/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *moby_array[];
extern void moby_call_switch_callback(u8 *, s32);
extern void moby_group_for_each(s32, s32);

/* Passes the switch value to the two mobys and the two handles listed in the object's pvars; a
   moby index of -1 is skipped. */
void trigger_set_links(u8 *moby, s32 on) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 *p = (s32 *)vars;
    s32 count = 1;
    s32 *q;
    do {
        s32 index = *p;
        count--;
        if (index != -1) {
            moby_call_switch_callback(moby_array[0] + (index << 8), on);
        }
        p++;
    } while (count >= 0);

    q = (s32 *)(vars + 8);
    for (count = 1; count >= 0; count--) {
        moby_group_for_each(*q++, on);
    }
}
