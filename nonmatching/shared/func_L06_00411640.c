/* Not matching yet: BYTES 24/1672 (6 words differ) (tools/try_func.py func_L06_00411640 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    f32 f10;
    f32 f14;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[8];
    u8 damage;
    u8 pad2A[2];
    u8 slot;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

typedef struct {
    vu0_q q;
} Quad1;

extern HitSlot D_0023EDC0[];
extern vu0_q D_0023ED80[];
extern s32 D_00222450;
extern f32 D_0022248C;
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 func_0043F9C8(vu0_q *, vu0_q *, vu0_q *, f32, f32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_0046BDD0(void *);
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern f32 func_004725D8(f32, f32);
extern void func_00473A88(void *, s32, s32);
extern Moby *func_00474DD0(Moby *, s32, s32);
extern void func_004777C8(Moby *, vu0_q, s32, f32, f32);
extern void func_0047B6A8(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern vu0_q func_004FE080(vu0_q, f32);
extern void func_L00_005EE7E8(Moby *, f32 *, f32 *, f32, f32, f32);
extern void func_L01_0042ED18(vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern vu0_q func_L01_0059EF68(void *, vu0_q, f32, f32, f32);
extern vu0_q func_L01_0059F420(void *, s32);

static __inline__ s32 is_outside(vu0_q v) {
    s32 outside = 0;

    if (vec_x(v) < 2.0f || vec_x(v) > 1021.0f || vec_y(v) < 2.0f || vec_y(v) > 1021.0f || vec_z(v) < 2.0f ||
        vec_z(v) > 1021.0f) {
        outside = 1;
    }
    return (u8)outside;
}

static __inline__ Moby *hitter_of(Moby *moby) {
    if (moby->slot == 0xFF || (&D_0023EDC0[0] + moby->slot)->moby != moby) {
        return 0;
    }
    return func_00474DD0(moby, 0x0FFFFFFF, 0);
}

static __inline__ void set(vu0_q *v, f32 x, f32 y, f32 z) {
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
}

static __inline__ void fall(vu0_q *v, f32 by) {
    *v = vu0_sub_z(*v, vu0_lit_x(by));
}

static __inline__ void normalize_in(vu0_q *unit, vu0_q *saved, vu0_q *cleared) {
    vu0_q sum;
    s32 bits, acc, q;

    sum = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = *cleared = zero;
    }
}

/* A shot that flies on under gravity until it hits something or leaves the level, and that a hit turns around. */
void func_L06_00411640(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q saved[2];
    vu0_q point[1];

    switch (moby->state) {
    case 0:
        vars->velocity = *(vu0_q *)&D_00222450;
        vars->f10 = 0.0f;
        vars->f14 = 0.0f;
        func_00473A88(moby, 1, -1);
        break;
    case 1: {
        Moby *hitter;

        func_L00_005EE7E8(moby, &vars->f10, &vars->f14, 0.35f, 0.0250000022f, -1.0f);
        hitter = hitter_of(moby);
        if (hitter != 0) {
            f32 speed;
            f32 spread;

            vars->velocity = hitter->position;
            speed = (f32)hitter->damage * 8.0f;
            spread = speed * 0.25f;
            speed = func_004725D8(speed - spread, speed + spread);
            vars->velocity = vu0_resize_copy_in(hitter->position, speed * 0.016666668f, saved);
            vars->velocity = func_004FE080(vars->velocity, 0.366666675f);
           point[0] = func_L01_0059EF68(moby, point[0], moby->scale * -10.0f, 0.0f, moby->scale * -1.5f);
            func_004777C8(moby, point[0], -1, moby->scale * 12.0f, 13.0f);
            func_004E1F90(0, 0, moby);
            func_00473A88(moby, 2, -1);
        }
        break;
    }
    case 2: {
        Quad1 probe;
        vu0_q next;
        vu0_q *position;

        if (is_outside(moby->position)) {
            func_0046BDD0(moby);
            break;
        }
        {
            s32 first;
            s32 second;

            fall(&vars->velocity, 0.00416666688f);
            position = &moby->position;
            next = moby->position;
            next = vu0_add_xyz(next, vars->velocity);
            probe.q = vu0_add_xyz(moby->position, vu0_scale_xyz(vars->velocity, vu0_lit_x(4.0f)));
            if (D_0022248C < 0.9f) {
                vu0_q back;

                set(&back, -vec_x(vars->velocity), -vec_y(vars->velocity), -vec_z(vars->velocity));
                back = vu0_scale_xyz(back, vu0_lit_x(0.35f));
                point[0] = func_L01_0059EF68(moby, point[0], moby->scale * -10.0f, 0.0f, moby->scale * -1.5f);
                func_L01_0042ED18(point[0], back, -100000.0f, moby->scale * 25.0f, -5.0f, 0x1E, 7, 5, 2, 0x40, 0);
            }
            if (func_00441088(position, &probe.q, 0x82, 0, 0) != 0) {
                vu0_q normal;
                vu0_q direction;
                vu0_q up;

                func_0046C1D8(moby, &first, &second);
                normal = D_0023ED80[0];
                normalize_in(&normal, &saved[0], &saved[1]);
                direction = vars->velocity;
                up = func_L01_0059F420(moby, 1);
                func_0043F9C8(&direction, &normal, &up, 0.4f, 0.2f);
                func_0047B6A8(moby, first, direction, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
                func_0041B500(moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, (s16)func_004725D8(2.0f, 4.0f),
                              moby->scale * 13.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, direction);
                func_004E1F90(1, 0, moby);
                func_0046BDD0(moby);
            } else {
                moby->position = next;
            }
        }
        break;
    }
    }
}
