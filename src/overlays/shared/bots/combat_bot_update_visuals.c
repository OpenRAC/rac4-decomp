#include "common.h"
#include "names/levels.h"
extern s32 func_00495A60(void);
extern s32 func_L00_005FC990(void *);
extern void func_004959C8(void);
extern void draw_callback_queue_add(void *, void *, s32);
/* Unless the bot is out of play, runs the per-frame visual update and, when it has not been
   queued this frame, queues the callback that draws under it. */
void combat_bot_update_visuals(u8 *moby) {
    u8 *pvars;
    if (func_00495A60() != 0) return;
    pvars = *(u8 **)(moby + 0xAC);
    func_L00_005FC990(moby);
    if (pvars[0x482] == 0) draw_callback_queue_add(func_004959C8, moby, 0);
}
