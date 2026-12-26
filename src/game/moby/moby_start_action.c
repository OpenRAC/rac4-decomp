#include "common.h"
#include "names/game.h"

typedef struct Obj Obj;
struct Obj { char _p[4]; u32 flags; char _p8[4]; s32 anim_dirty; char _p10[0x22]; u8 jump_state; u8 action; char _p34; u8 blend_frames; char _p36[0x32]; f32 start_frame; void (*callback)(s32, s32); };
Obj *moby_get_motion_vars(s32);
void moby_stop_action(s32, s32, s32);
/* Starts action `action` (below 33) on a moby: stops the current one, stores the update callback
   and start frame, and calls the callback with event 0. Returns 1 if the action runs, 0 if the
   moby is locked or has a nonzero jump state and no lock is asked for. */
s32 moby_start_action(s32 moby, s32 action, void (*callback)(s32, s32), s32 lock, s32 call_every_frame, s32 skip_blend_wait, f32 start_frame) {
    Obj *motion = moby_get_motion_vars(moby);
    if (motion == 0) {
        return 0;
    }
    if (motion->flags & 0x80) {
        return 0;
    }
    if (motion->action == action) {
        return 1;
    }
    if (lock == 0 && motion->jump_state != 0) {
        return 0;
    }
    if (action >= 33) {
        return 0;
    }
    if (motion->action != 0) {
        moby_stop_action(moby, motion->action, 0);
    }
    motion->action = action;
    motion->callback = callback;
    motion->start_frame = start_frame;
    motion->flags &= ~0x40000;
    motion->anim_dirty = 1;
    if (skip_blend_wait != 0) {
        motion->blend_frames = 0;
    }
    if (lock != 0) {
        motion->flags |= 0x80;
    }
    if (call_every_frame != 0) {
        motion->flags |= 0x20000;
    }
    if (motion->callback != 0) {
        motion->callback(moby, 0);
    }
    return 1;
}
