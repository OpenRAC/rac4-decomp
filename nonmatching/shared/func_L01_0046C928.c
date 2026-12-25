/* Not matching yet: BYTES 70/668 (30 words differ) (tools/try_func.py func_L01_0046C928 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef struct {
    vu0_q position;
    f32 angle;
    f32 spin;
    s32 timer;
    struct Moby *owner;
    u8 pad20[0x10];
} Spark;

typedef struct {
    u8 pad0[0x18];
    struct Moby *target;
} Vars;

typedef struct Moby {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0x20];
    vu0_q front;
} Moby;

extern Spark D_00399A50[];
extern s32 func_004534D0(s32 *);
extern f32 func_00453B10(f32, f32);
extern void func_L01_0046CBC8(Moby *, vu0_q *, s32);

/* Stores a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_to(&r, v);
    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* v scaled by the square root of 2, whose word stays in a register over a loop. */
static __inline__ vu0_q scale_root2(vu0_q v) {
    vu0_q x;
    s32 word;

    __asm__("lui %0, 0x3FB5" : "=r"(word));
    __asm__("ori %0, %0, 0x4F3" : "+r"(word));
    __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
    x = vu0_scale(v, x);
    return x;
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, scale_root2(quat));
}

/* Draws and moves the sparks of an object: they circle around its direction and drift along it. */
void func_L01_0046C928(Moby *moby) {
    Vars *vars = moby->vars;
    Spark *sparks = D_00399A50;
    s32 i;

    for (i = 0; i < 12; i++) {
        Spark *spark = &sparks[i];

        if (spark->owner == moby) {
            vu0_q front = unit_of(vars->target->front);
            f32 part = (f32)spark->timer / 37.0f;
            vu0_q point;

            turn_about(&point, spark->position, vu0_from_quad(front), spark->angle);
            func_L01_0046CBC8(moby, &point, part * 128.0f);
            spark->angle = func_00453B10(spark->angle, spark->spin);
            {
                vu0_q step = vu0_resize_copy(vu0_from_quad(front), 0.04f);

                spark->position = vu0_add_xyz(spark->position, step);
            }
            if (func_004534D0(&spark->timer)) {
                spark->owner = 0;
            }
        }
    }
}
