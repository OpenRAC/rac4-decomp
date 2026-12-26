#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Vars {
    u8 pad0[0x50];
    s32 f50;
    u8 pad54[0x170 - 0x54];
    vu0_q velocity; /* z is negative while it falls */
} Vars;

extern void moby_set_time_scale(void *, f32, s32);
extern void moby_jump_sync_anim(void *, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Handles the object's messages: message 1 starts its effect and clears two flags while it falls,
   message 4 plays its animation. */
s32 hover_drone_jump_anim_callback(void *obj, s32 message) {
    Vars *vars = *(Vars **)((u8 *)obj + 0xAC);

    switch (message) {
    case 1:
        moby_set_time_scale(obj, 1.0f, 1);
        moby_jump_sync_anim(obj, 4.5f, 12.5f, 20.5f);
        if (vu0_lane_z(vars->velocity) < 0.0f) {
            vars->f50 &= ~0xC00;
        }
        break;
    case 4:
        moby_set_state(obj, 0x12, 6);
        break;
    }
    return 1;
}
