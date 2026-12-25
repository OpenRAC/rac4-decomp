/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct State State;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    vu0_q f20[3];
    u8 pad50[0x5C];
    State *fAC;
} Moby;

struct State {
    Moby *f0;
    u8 pad4[8];
    Moby *fC;
};

typedef struct {
    vu0_q f0, f10, f20, f30;
} End;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
} Hit;

typedef struct {
    vu0_q q;
} Vector;

extern Hit D_00239860;
extern s32 func_00453D80(void *);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_0041CC68(End *, s32, vu0_q, vu0_q, f32, f32);

/* A direction scaled to a random length. */
static __inline__ vu0_q reach(vu0_q way, f32 low, f32 high) {
    return vu0_scale_xyz(way, vu0_float_x(func_00472EB8(low, high)));
}

/* A point moved a random way along two axes. */
static __inline__ vu0_q spread(const vu0_q *point, const vu0_q *axes) {
    vu0_q side = reach(axes[0], -0.4f, 3.0f);
    vu0_q middle = vu0_add_xyz(*point, side);

    side = reach(axes[1], -1.5f, 1.5f);
    return vu0_add_xyz(middle, side);
}

/* Starts a new beam from a point to a random place on the object it is tied to, when its timer has run out. */
void func_0041CF40(Moby *moby, End *ends, vu0_q point, u8 *count, void *timer) {
    State *state = moby->fAC;
    Vector from, to;
    vu0_q normal, start, place;

    ends[0].f10 = point;
    if (func_00453D80(timer) == 0) {
        return;
    }
    if (*count != 0) {
        return;
    }
    {
        Moby *target = state->fC;
        vu0_q *axes;

        *count = (func_00472E70(10, 20) * 5 + 2) / 6;
        if (state->f0 != 0) {
            func_0046D258(state->f0, func_00472E70(0, 2), &point);
        }
        axes = target->f20;
        from.q = spread(&point, axes);
        to.q = vu0_add_xyz(from.q, vu0_scale_xyz(axes[2], vu0_const_x(0xC0A00000)));
        from.q = vu0_add_xyz(from.q, vu0_scale_xyz(axes[2], vu0_const_x(0x40A00000)));
        if (coll_test_line(&from.q, &to.q, 2, state->fC, 0) != 0) {
            Hit *hit = &D_00239860;

            from.q = point;
            to.q = hit->f0;
            coll_test_line(&from.q, &to.q, 2, state->fC, 0);
            normal = hit->f20;
            place = hit->f0;
            vu0_normalize(&normal);
        } else {
            normal = axes[2];
            place = to.q;
        }
    }
    ends[1].f10 = place;
    if (state->f0 != 0) {
        start = state->f0->f10;
    } else {
        func_0046D258(moby, 1, &start);
    }
    func_0041CC68(ends, 0, point, start, 1.3f, -1.0f);
    func_0041CC68(ends, 1, vu0_add_xyz(place, normal), place, 1.25f, -0.25f);
}
