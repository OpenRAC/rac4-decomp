#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 f00[0x408];
    u8 respawns;
} DroneVars;

typedef struct {
    u8 f00[0x20];
    u8 state;
    u8 f21[0x10];
    u8 f31;
    u8 f32[2];
    u16 mode_flags;
    u8 f36[0x76];
    DroneVars *vars;
} DroneMoby;

extern void func_00591BD8(DroneMoby *o, u8 state, s32 type);
extern s32 encounter_refund_reinforcement(u8 *object);
extern void spawn_link_clear(void *arg0);
extern void moby_pool_release(void *);
extern void moby_unit_disable(u8 *obj);

/* Takes the drone out of play: releases its links and puts it in state 15. A drone without the
   respawn byte at +0x408 is removed; otherwise, when the second argument is zero, it is hidden
   with state 0xFD. */
void drone_destroy(DroneMoby *moby, s32 keep_visible) {
    DroneVars *vars;

    vars = moby->vars;
    encounter_refund_reinforcement((u8 *)moby);
    spawn_link_clear(moby);
    moby_unit_disable((u8 *)moby);
    func_00591BD8(moby, 0xF, 7);
    if (vars->respawns == 0) {
        moby_pool_release(moby);
        return;
    }
    if (keep_visible == 0) {
        moby->state = 0xFD;
        moby->f31 = 0;
        moby->mode_flags |= 3;
    }
}
