#include "common.h"
#include "names/levels.h"

extern void func_L00_005F1400(s32, s32);
extern void moby_target_slots_release(s32);
extern void frame_queue_push(s32);
extern void frame_queue_flush(void);

// Switch the player's follow-up handling on its +0x25D4/+0x25CC state values:
// in state 0x14 or 0x76 run the release variant (`moby_target_slots_release`), otherwise
// the update variant (`frame_queue_push`, `frame_queue_flush`).
void hero_update_target_listing(u8 *player) {
    u8 *p = player;
    if (*(s32 *)(p + 0x25D4) == 0x14 || *(s32 *)(p + 0x25CC) == 0x76) {
        func_L00_005F1400(*(s32 *)(p + 0x2EF0), 0);
        moby_target_slots_release(*(s32 *)(p + 0x2EF0));
    } else {
        func_L00_005F1400(*(s32 *)(p + 0x2EF0), 1);
        frame_queue_push(*(s32 *)(p + 0x2EF0));
        frame_queue_flush();
    }
}
