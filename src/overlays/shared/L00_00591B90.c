/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 sound;
    s32 min;
    s32 max;
    s32 timer;
    s32 handle;
} Vars;

extern vu0_q D_0022C9C0[];
extern char *func_00453EB0(s16);
extern s32 func_004534D0(s32 *);
extern s32 func_L00_0066D510(s32, s32, void *, s32);
extern vu0_q func_00477B90(f32);
extern s32 func_00472560(s32);

static __inline__ s32 in_box(vu0_q p, vu0_q extent) {
    s32 inside = 0;
    if (fabs_asm(vec_x(p)) <= fabs_asm(vec_x(extent)) + 1.0f && fabs_asm(vec_y(p)) <= fabs_asm(vec_y(extent)) + 1.0f &&
        fabs_asm(vec_z(p)) <= fabs_asm(vec_z(extent)) + 1.0f) {
        inside = 1;
    }
    return inside;
}

/* Update of a box that plays one-shot sounds: while the camera is inside and the sound is not already
   playing, each time the timer runs out it plays it at a random point of the box. extent is read before it
   is set, as on the disc: only its w is left. */
void func_L00_00591B90(u8 *self) {
    vu0_q local, extent;
    f32 radius;
    s32 acc;
    vu0_q xy;
    Vars *vars;

    local = vu0_sub_xyz(D_0022C9C0[0], *(vu0_q *)(self + 0x40));
    local = vu0_set_w(local, vu0_w_bits(0));
    radius = *(f32 *)(self + 0xC);
    xy = vu0_quad_floats(radius, radius);
    extent = vu0_set_xyz(extent, vu0_join(xy, vu0_pair_mixed(radius, 0)));
    local = vu0_turn_acc(local, (vu0_q *)(self + 0x50), acc);
    extent = vu0_turn_acc(extent, (vu0_q *)(self + 0x50), acc);
    vars = *(Vars **)(self + 8);
    if ((u8)in_box(local, extent)) {
        s32 busy = 0;
        char *slot = func_00453EB0(vars->handle);
        if (slot && self == *(u8 **)(slot + 0x40)) busy = *(u8 *)(slot + 0x10) != 0;
        if (busy) return;
        if (func_004534D0(&vars->timer)) {
            vars->handle = func_L00_0066D510(vars->sound, 0, self, 0x400);
            if (vars->handle != -1) {
                vu0_q point = vu0_add_xyz(vu0_turn(func_00477B90(1.0f), (vu0_q *)(self + 0x10)), *(vu0_q *)(self + 0x40));
                char *playing = func_00453EB0(vars->handle);
                if (playing) *(vu0_q *)(playing + 0x20) = point;
            }
            if (vars->max > 0) vars->timer = (s32)((vars->min + func_00472560(vars->max - vars->min)) * 60.0f);
        } else {
            vars->handle = -1;
        }
    }
}
