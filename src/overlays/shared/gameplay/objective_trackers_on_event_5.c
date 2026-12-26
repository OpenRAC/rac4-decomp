#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern void objective_tracker_count_event(void *, s32, s32);
extern u8 *moby_active_list_head;
/* Reports event 5 to every class 0x2682 objective tracker in the list. */
void objective_trackers_on_event_5(void) {
    u8 *moby = moby_active_list_head;
    while (moby != 0) {
        if (*(s16 *)(moby + 0xBC) == 0x2682) objective_tracker_count_event(moby, 5, -1);
        moby = *(u8 **)(moby + 0x28);
    }
}
