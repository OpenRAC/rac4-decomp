#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L00_005B0038(void *, void *, s32);
extern void vehicle_wreck_tick_pulses(u8 *arg0);
extern s32 tracked_moby_slot_lacks_20ab(s32 arg0);
extern void tracked_mobys_update();
extern u8 *tracked_mobys_short[];
extern s32 draw_callbacks_short;

/* runs `vehicle_wreck_tick_pulses` on each live slot, then queues `tracked_mobys_update` */
void tracked_mobys_tick_and_queue_draw(s32 arg0) {
    s32 i;

    for (i = 0; i < 0x19; i++) {
        if (tracked_moby_slot_lacks_20ab(i) == 0) {
            vehicle_wreck_tick_pulses(tracked_mobys_short[i]);
        }
    }
    func_L00_005B0038(&draw_callbacks_short, tracked_mobys_update, arg0);
}
