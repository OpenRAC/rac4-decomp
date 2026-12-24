/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct { vu0_f4 f0; vu0_q f10; } Swing;
typedef struct { vu0_q f0, f10, f20, f30, f40, f50, f60; } Pose;
typedef struct { u8 pad0[0xC0]; vu0_q basis[3]; } Moby;

extern void func_0041D120(Swing *, Pose *);
extern vu0_q func_00477F80(vu0_q, vu0_q, s32, f32);

/* Adds a vector to a point. */
static __inline__ void move(vu0_q *point, const vu0_q *by) {
    *point = vu0_add_xyz(*point, *by);
}

/* Works out a swinging moby's next pose around a point and moves its swing on by a step. */
void func_0041D270(Moby *moby, vu0_q origin, Swing *swing, Pose *pose, f32 step) {
    vu0_q from, to, away, first;
    const vu0_q *axes;
    s32 acc;

    if (vu0_lane_w(*(vu0_q *)&swing->f0) >= 1.0f) {
        func_0041D120(swing, pose);
    }
    axes = moby->basis;
    first = *(vu0_q *)&swing->f0;
    from = vu0_turn_acc(first, axes, acc);
    to = vu0_turn_acc(swing->f10, axes, acc);
    pose->f10 = origin;
    away = vu0_sub_xyz(from, to);
    pose->f50 = func_00477F80(from, to, 0, vec_w(first));
    pose->f60 = away;
    pose->f20 = to;
    move(&pose->f50, &origin);
    *(vu0_q *)&swing->f0 = vu0_add_w(*(vu0_q *)&swing->f0, vu0_float_x(step));
}
