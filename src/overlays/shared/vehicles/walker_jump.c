/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x40];
    vu0_q *(*f40)(void *);
} WalkerOwnerMethods;

typedef struct {
    u8 pad0[0x1F];
    u8 f1F;
    u8 pad20[0x14];
    f32 jump_speed;
    u8 pad38;
    s8 f39;
    u8 pad3A[0x12];
    WalkerOwnerMethods *f4C;
    s32 claimed_legs[2];
    u8 pad58[0x26C];
    s8 f2C4[4];
} WalkerLegsVars;

typedef struct {
    u8 pad0[0xB8];
    void *fB8;
} Owner;

extern void moby_set_state(void *, s32, s32);

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Throws the mover up to the given height: frees its two slots and sets the upward speed. */
void walker_jump(Owner *moby, WalkerLegsVars *vars, f32 height) {
    s32 i;
    vu0_q *velocity = vars->f4C->f40(moby->fB8);

    for (i = 0; i < 2; i++) {
        s32 slot = vars->claimed_legs[i];
        if (slot >= 0) {
            vars->f2C4[slot] = -1;
            vars->claimed_legs[i] = -1;
        }
    }
    vars->f39 = -1;
    vars->jump_speed = sqrt_asm((height + height) / 0.00555555569f) * 0.00555555569f;
    *velocity = max_z(*velocity, vu0_float_x(vars->jump_speed / 3.0f));
    vars->f1F = 0;
    moby_set_state(moby, 3, -1);
}
