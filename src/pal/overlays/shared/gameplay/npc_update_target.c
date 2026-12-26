#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 moby_handle_hit(void *);
extern s32 sound_play_moby(s32, s32, void *);
extern void frame_queue_push_ntsc(s32);
extern s32 target_list_update(void *);
extern s32 timer_tick_pal(s32 *);

/* Update the object's target position and clear its timed flag on expiry. */
s32 npc_update_target(u8 *obj)
{
    u8 *vars = *(u8 **)(obj + 0xAC);
    s32 state;
    s32 index;

    vars[0x48A] = 0;
    state = obj[0x20];
    if (state == 12 || state == 13)
        return 0;
    if ((u8)state == 10 || (u8)state == 8)
        return 0;

    if ((*(u64 *)(obj + 0x50) & 0x10FF00000000UL) == 0xB00000000UL)
        obj[0x55] |= 0x10;

    *(s32 *)(vars + 0x498) = 0;
    if (moby_handle_hit(obj)) {
        if (vars[0x38E] == 1)
            sound_play_moby(6, 0, obj);
        if (*(f32 *)(vars + 0x348) <= 0.0f)
            sound_play_moby(0, 0, obj);
    }
    frame_queue_push_ntsc((s32)obj);
    target_list_update(obj);

    if (*(s32 *)(vars + 0x60)) {
        *(vu0_q *)(vars + 0x4E0) = *(vu0_q *)(vars + 0x50);
        *(s32 *)(vars + 0x498) = 1;
    } else {
        index = *(s32 *)(vars + 0x74);
        if (index >= 0) {
            u8 *entry = vars + index * 4;
            u8 *target = *(u8 **)(entry + 0xA0);
            if (target != NULL) {
                *(vu0_q *)(vars + 0x4E0) = *(vu0_q *)(target + 0x10);
                *(s32 *)(vars + 0x498) = 1;
            }
        }
    }

    if (*(s32 *)(vars + 0x4B0) >= 0 && timer_tick_pal((s32 *)(vars + 0x4B0))) {
        vars[0x38F] = 0;
        *(s32 *)(vars + 0x4B0) = -1;
    }
    return 1;
}
