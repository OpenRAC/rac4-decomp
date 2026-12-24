/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xA0 - 0x20];
    union { vu0_q fA0; struct { u8 padA0[0xC]; struct Vars *vars; } a; } u;
        u8 padB0[0xF8 - 0xB0];
    f32 fF8;
} Moby;
typedef struct Pad {
    u8 pad0[0x56C];
    void (*send)(struct Pad *, u8 *, s32, s32);
    s32 f570;
    u8 f574[4];
    u8 f578;
    u8 pad579;
    u8 f57A;
    u8 f57B;
} Pad;
typedef struct Vars {
    u8 pad0[0xE0];
    Moby *fE0;
    Pad pad;
} Vars;

extern Moby *D_003660F8[10];
extern f32 func_004539F0(f32, f32);
extern void func_0048FB70(void *, void *, s32);

static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(a, a)), saved));
}

static __inline__ s32 closer(vu0_q b, vu0_q a, f32 limit) {
    f32 distance = distance_xy(b, a);
    s32 result = 1;
    if (!(distance < limit)) {
        result = 0;
    }
    return (u8)result;
}

static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Steers a pad of its own by the object nearest to the owner: points its stick towards it while it is within reach; then sends the pad's bytes. */
void func_L01_00443848(Moby *moby) {
    Vars *vars;
    Moby *target, *best, *other;
    Pad *pad;
    f32 distance, turn;
    s32 i;

    best = 0;
distance = 0.0f;
    vars = moby->u.a.vars;
    target = vars->fE0;
    pad = &vars->pad;
    for (i = 0; other = D_003660F8[i], i < 10; i++) {
        if (other && other != target) {
            if (!best || closer(target->u.fA0, other->u.fA0, distance)) {
                best = other;
                distance = distance_xy(target->u.fA0, best->u.fA0);
            }
        }
    }
    turn = 0.0f;
    if (best) {
        turn = heading(best->u.fA0, moby->f10);
    }
    if (distance >= 2.0f) {
        s32 vf15;
        f32 across = -vec_x(vu0_call_c78_lo(turn, vf15));
        f32 along = vec_x(vu0_call_c88(turn, vf15));

        pad->f57B = (s32)(along * 127.0f + 127.0f);
        pad->f57A = (s32)(across * 127.0f + 127.0f);
    }
    if (!pad->f574[0]) {
        s32 count = (pad->f574[1] & 0xF) * 2 + 2;
        if (count > 20) {
            count = 20;
        }
        if (pad->send) {
            pad->send(pad, pad->f574, count, pad->f570);
        }
        func_0048FB70(pad, pad->f574, count);
    }
}
