#include "common.h"
#include "names/levels.h"
extern void func_L01_00498CC8(void *, s32, s32);
extern u8 *D_00222D34;
/* Reports event 5 to every class 0x2682 objective tracker in the list. */
void objective_trackers_on_event_5(void) {
    u8 *moby = D_00222D34;
    while (moby != 0) {
        if (*(s16 *)(moby + 0xBC) == 0x2682) func_L01_00498CC8(moby, 5, -1);
        moby = *(u8 **)(moby + 0x28);
    }
}
