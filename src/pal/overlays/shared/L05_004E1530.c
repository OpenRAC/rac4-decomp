/* cflags: @divpad -mvu0-use-vf0-vf5 -malign-loops=2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    s32 x00[10];
    f32 rate;
    s32 x2C[3];
} Timing;

typedef struct {
    char pad000[0x130];
    vu0_q target;
    char pad140[4];
    void *x144;
    char pad148[0x258 - 0x148];
    s32 side;
    s32 wait;
} Vars;

typedef struct {
    char pad00[0x54];
    u8 animation;
    u8 x55;
    char pad56[0xAC - 0x56];
    Vars *vars;
    char padB0[2];
    s16 xB2;
    char padB4[0xC];
    vu0_q direction;
} Moby;

extern void func_004740D0(Moby *, s32, f32);
extern void func_00474148(Moby *, s32, s32, f32);
extern s32 anim_passed_frame_mp(void *, f32);
extern f32 func_L01_00653FD8(f32);
extern void func_0046D160(Moby *, s32, vu0_q *);
extern void func_L05_004E0F48(Moby *, vu0_q *, u32, s32, s32, s32);
extern Timing *func_L00_00705200(s32);

static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Fires from the side whose turn it is, once the arm is ready, and sets the time until the next shot. */
void func_L05_004E1530(Moby *moby, s32 active, s32 paced) {
    Vars *vars = moby->vars;
    vu0_q bone[4];
    vu0_q aim;
    f32 speed;
    s32 next;

    if (!active) {
        if (moby->x55 & 2) {
            func_004740D0(moby, 2, 0.0f);
        }
        vars->wait = -1;
        return;
    }
    if (vars->wait < 0) {
        vars->wait = 0;
    }
    if (anim_passed_frame_mp(vars->x144, 1.0f) || anim_passed_frame_mp(vars->x144, 7.0f)) {
        next = vars->side ^ 1;
        if (moby->animation != next) {
            func_00474148(moby, next, 4, 4.0f);
        }
        speed = func_L01_00653FD8(1.2f);
        func_0046D160(moby, vars->side + 2, bone);
        aim = vu0_sub_xyz(vars->target, bone[3]);
        if (dot_of(aim, bone[0]) > 0.0f) {
            aim = vu0_resize_at_slot(&aim, speed);
        } else {
            vu0_q *rest;

            do {
                rest = &moby->direction;
            } while (0);
            aim = vu0_resize_at_slot(rest, speed);
        }
        func_L05_004E0F48(moby, &aim, 0xFFFFFFFF, vars->side, -1, moby->xB2);
        if (paced) {
            Timing timing = *func_L00_00705200(3);
            s32 frames = 8.0f / timing.rate;

            vars->wait = (frames * 5 + 2) / 6;
        } else {
            vars->wait = 7;
        }
    }
}
