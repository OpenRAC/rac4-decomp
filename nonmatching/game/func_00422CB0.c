/* Not matching yet: BYTES 98/1096 (29 words differ) (tools/try_func.py func_00422CB0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"

/* What a cloud of dust keeps: the plane it lies on, where it blows to and its points. */
typedef struct {
    vu0_q v[10];
    f32 radius;
    u8 padA4[0x1A];
    u8 moving;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern vu0_q D_002212B0;
extern vu0_q D_00239780[];
extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);

/* Stores a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* A vector scaled to length 1, by value. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_to(&r, v);
    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn about a unit axis; x has the sine and the cosine of half the angle. */
static __inline__ void quat_to(vu0_q *quat, const vu0_q *unit, const vu0_q *x) {
    *quat = vu0_sub_y_w(vu0_scale_xyz(*unit, *x), vu0_clear(), *x);
}

/* The quaternion of a turn about an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    quat_to(quat, &unit, &lanes);
}

static __inline__ vu0_q spin_back(vu0_q v, vu0_q q) {
    vu0_q t;
    s32 acc;

    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(v));
    __asm__("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v), "j"(q));
    __asm__("vopmsub.xyz %0, %1, %2" : "=j"(t) : "j"(v), "j"(q), "l"(acc));
    __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q), "j"(t));
    __asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v));
    __asm__("vopmsub.xyz %0, %1, %2" : "+j"(v) : "j"(t), "j"(q), "l"(acc));
    return v;
}

/* A vector turned about an axis. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = spin_back(*v, vu0_scale_root2(*quat));
}
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    { vu0_q r = in; spin_to(out, &r, &quat); }
}

static __inline__ void set_x(vu0_q *out, const vu0_q *v, const vu0_q *lane) {
    *out = vu0_set_x(*v, *lane);
}

/* Puts x into a vector. */
static __inline__ void put_x(vu0_q *out, const vu0_q *v, f32 x) {
    vu0_q lane = vu0_float_x(x);

    set_x(out, v, &lane);
}

static __inline__ void set_y(vu0_q *out, const vu0_q *v, const vu0_q *lane) {
    *out = vu0_set_y(*v, *lane);
}

/* Puts y into a vector. */
static __inline__ void put_y(vu0_q *out, const vu0_q *v, f32 y) {
    vu0_q lane = vu0_float_x(y);

    set_y(out, v, &lane);
}

static __inline__ void set_z(vu0_q *out, const vu0_q *v, const vu0_q *lane) {
    *out = vu0_set_z(*v, *lane);
}

/* Puts z into a vector. */
static __inline__ void put_z(vu0_q *out, const vu0_q *v, f32 z) {
    vu0_q lane = vu0_float_x(z);

    set_z(out, v, &lane);
}

static __inline__ void set_w(vu0_q *out, const vu0_q *v, const vu0_q *lane) {
    *out = vu0_set_w(*v, *lane);
}

/* Puts w into a vector. */
static __inline__ void put_w(vu0_q *out, const vu0_q *v, f32 w) {
    vu0_q lane = vu0_w_float(w);

    set_w(out, v, &lane);
}

/* The sum of two vectors. */
static __inline__ void sum_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* A point on a circle on the ground. */
static __inline__ void polar_to(vu0_q *out, f32 length, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_lanes_xy(vu0_call_c60(angle, vf15), pair);
    *out = vu0_set_x(*out, vu0_float_x(pair[0] * length));
    *out = vu0_set_y(*out, vu0_float_x(pair[1] * length));
}

/* The product of two vectors, as a number. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    return vu0_stored_x(vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones()));
}

/* FAKEMATCH: the disc saves $s4, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_00422CB0(Moby *moby) __attribute__((register_precision(s4, 128)));

static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}
static __inline__ void sub_to(vu0_q *v, vu0_q step) {
    *v = vu0_sub_xyz(*v, step);
}
static __inline__ vu0_q step_of(vu0_q to, vu0_q from) {
    vu0_q r;

    r = to;
    sub_to(&r, from);
    return r;
}
static __inline__ void sub_from(vu0_q *v, const vu0_q *step) {
    *v = vu0_sub_xyz(*v, *step);
}
static __inline__ vu0_q difference(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*a, *b);
}
/* Lays the eight points of a cloud of dust: around the moby on the ground, or in a fan towards the camera. */
void func_00422CB0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q up;
    vu0_q aim;
    vu0_q heading, step;
    vu0_q offset;
    f32 half = vars->radius * 0.5f;
    f32 length;
    vu0_q *to;
    s32 i;

    if (vars->moving == 0) {
        f32 height = func_00473FE8(moby->position, 0, 0, 3.0f, 32.0f);

        up = unit_of(D_00239780[0]);
        vars->v[0] = up;
        vars->v[0] = vu0_set_w(vars->v[0], vu0_w_float(height));
        for (i = 0; i < 8; i++) {
            f32 angle;

            length = i < 3 ? func_004725D8(0.0f, half) : func_004725D8(half, vars->radius);
            angle = func_00472690();

            offset = 0;
            polar_to(&offset, length, angle);
            to = &vars->v[i];
            to[2] = vu0_add_xyz(offset, moby->position);
            to[2] = vu0_set_z(to[2], vu0_float_x(((f32 *)&vars->v[0])[3]));
            to[2] = vu0_set_w(to[2], vu0_w_float(length));
        }
    } else {
        vu0_q position = moby->position;
        vu0_q camera = D_002212B0;
        vu0_q step;
        f32 height;

        step = vu0_sub_xyz(camera, position);
        height = dot(vars->v[0], step);
        step = vu0_scale_xyz(vars->v[0], vu0_float_x(height));
        position = vu0_add_xyz(position, step);
        step = position;
        camera = vu0_sub_xyz(camera, step);
        step = camera;
        aim = step;
        vu0_normalize(&aim);
        step = aim;
        vars->v[1] = step;
        for (i = 0; i < 8; i++) {
            f32 angle;

            offset = 0;
            angle = func_00472690();
            turn_about(&offset, step, vars->v[0], angle);
            length = i < 3 ? func_004725D8(0.0f, half) : func_004725D8(half, vars->radius);
            offset = vu0_scale_xyz(offset, vu0_float_x(length));
            to = &vars->v[i];
            to[2] = vu0_add_xyz(offset, moby->position);
            to[2] = vu0_set_w(to[2], vu0_w_float(length));
        }
    }
}
