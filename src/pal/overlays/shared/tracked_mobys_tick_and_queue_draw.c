#include "common.h"
#include "pal/l01_callback_head.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 D_0039D230[];
extern s32 tracked_moby_slot_lacks_20ab(s32);
extern void vehicle_wreck_tick_pulses(void *);
extern void tracked_mobys_update(void);
extern void callback_list_append_pal(void *, void (*)(), s32);

void tracked_mobys_tick_and_queue_draw(s32 context)
{
    s32 index = 0;
    s32 *slot = D_0039D230;

    do {
        if (tracked_moby_slot_lacks_20ab(index) == 0)
            vehicle_wreck_tick_pulses((void *)*slot);
        index++;
        slot++;
    } while (index < 0x19);

    callback_list_append_pal(&draw_callbacks, tracked_mobys_update, context);
}
