/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x6F0];
    vu0_q plane;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x2E40];
    Moby *body;
} Player;

typedef struct {
    u8 pad0[0x18];
    Moby *object;
    s32 kind;
    vu0_q point;
} Hit;

extern Player *D_0021E808;
extern Hit D_00242340;
extern s32 func_00441088(vu0_q *, vu0_q *, s32, Moby *, s32);

static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

static __inline__ void raise(vu0_q *v, vu0_q by) {
    *v = vu0_add_z(*v, by);
}

/* Stores a plane, and if its w is not negative replaces that by the height of what lies under the point. */
void func_L01_004A36B0(Moby *moby, vu0_q plane) {
    Vars *vars = moby->vars;

    vars->plane = plane;
    if (0.0f <= vec_w(plane)) {
        f32 height = vu0_lane_z(D_0021E808->fA0);
        vu0_q to;
        vu0_q from;
        f32 low;

        to = plane;
        low = vu0_load_f(&((f32 *)&vars->plane)[2]) - 16.0f;
        set_z(&to, low > 0.01f ? low : 0.01f);
        from = vars->plane;
        raise(&from, vu0_const_x(0x40000000));
        if (func_00441088(&from, &to, 0, moby, 0)) {
            Hit *hit = &D_00242340;

            if (hit->object == 0 || hit->object != D_0021E808->body) height = vu0_lane_z(hit->point);
        }
        vars->plane = vu0_set_w(vars->plane, vu0_w_float(-height));
    }
}
