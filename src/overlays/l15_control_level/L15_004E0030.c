/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xBC - 0x21];
    s16 class_id;
} Beam;

typedef struct {
    u8 pad0[0x108];
    void *body;
    u8 pad10C[0x1B4 - 0x10C];
    f32 power;
    u8 pad1B8[0x368 - 0x1B8];
    Beam *beams[6];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x69 - 0x20];
    u8 kind;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q q;
} Vector;

/* One entry of the lights: four numbers, then a place with its size in w. */
typedef struct {
    vu0_q shape;
    vu0_q place;
} Light;

/* The calls that move a beam. */
typedef struct {
    u8 pad0[8];
    void (*set_end)(Beam *, vu0_q *);
    void (*set_start)(Beam *, vu0_q *);
} BeamCalls;

s32 D_00222130 = 0;
s32 D_0022213C = 0;

extern s32 D_002224A0[2];
extern Light D_00264200[];
extern vu0_q D_0039A930[2];
extern vu0_q D_0039A950[2];
extern f32 D_0039A970[];
extern f32 D_0039A990[];
extern s32 D_0039A9B0[];
extern u8 D_003AB238[];

extern s32 func_001633D0(void);
extern Beam *func_0044E100(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern void func_0046C978(void *, s32, vu0_q *);
extern s32 func_00472590(s32, s32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern BeamCalls *func_L01_00433820(s32, s32, s32 *);
extern void func_L15_004DE3D8(Moby *, f32, s32, vu0_q, vu0_q);
extern void func_L15_004DEB98(Moby *, s32, f32);

/* Four numbers as a vector. */
static __inline__ vu0_q vector_of(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_pair_floats(x, y), vu0_pair_floats(z, w));
}

/* A random number from 0 to 1. */
static __inline__ f32 random_part(void) {
    return (f32)(func_001633D0() % 0x8000) / 32768.0f;
}

/* The cross product of the lines from a point to two others, at a length. */
static __inline__ vu0_q across(vu0_q at, vu0_q line, f32 length) {
    vu0_q saved[2];

    return vu0_resize_copy_in(vu0_cross_xyz(at, line, at), length, saved);
}

/* Stores a vector at a length of 1. */
static __inline__ void unit_at(vu0_q *to, vu0_q v) {
    *to = v;
    vu0_normalize(to);
}

/* The quaternion of a turn about a unit axis; half is half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes, clear, quat;

    lanes = vu0_c60_apart(half, vf15);
    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(clear));
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(axis), "j"(lanes));
    __asm__("vsuby.w %0, %1, %2y" : "+j"(quat) : "j"(clear), "j"(lanes));
    return quat;
}

/* v turned about a unit axis. */
static __inline__ vu0_q turned(vu0_q v, vu0_q axis, f32 angle) {
    return vu0_spin_back(v, vu0_scale_root2(axis_quat(axis, angle * 0.5f)));
}

/* Keeps the six beams between the two arms of the object alive: draws the strips, sets the light and makes a new beam or
 * moves the old one to a random point of its strip. */
void func_L15_004E0030(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q a, b, c, d;
    s32 size;
    BeamCalls *calls;
    s32 i;

    if (moby->kind == 3) {
        func_0046C978(vars->body, 8, &a);
        func_0046C978(vars->body, 9, &b);
        func_0046C978(vars->body, 8, &c);
        func_0046C978(vars->body, 9, &d);
        func_004756E0(a, c, vars->power);
        func_004756E0(b, d, vars->power);
        func_L15_004DEB98(moby, 0, vars->power);
        func_L15_004DEB98(moby, 1, vars->power);
        func_L15_004DE3D8(moby, vars->power, D_00222130, D_0039A950[0], D_0039A950[1]);
        func_L15_004DE3D8(moby, vars->power, D_00222130, D_0039A930[0], D_0039A930[1]);
        if (D_00222130 % 5 == 0) {
            func_L15_004DEB98(moby, 2, vars->power);
            func_L15_004DEB98(moby, 3, vars->power);
        }
    } else {
        func_0046C978(moby, 0, &a);
        func_0046C978(moby, 1, &b);
        func_0046C978(moby, 2, &c);
        func_0046C978(moby, 3, &d);
        func_004756E0(a, c, vars->power);
        func_004756E0(b, d, vars->power);
        func_L15_004DE3D8(moby, vars->power, D_00222130, a, c);
        func_L15_004DE3D8(moby, vars->power, D_00222130, b, d);
        func_L15_004DEB98(moby, 0, vars->power);
        func_L15_004DEB98(moby, 1, vars->power);
    }
    size = 0;
    calls = func_L01_00433820(0x2018, 0, &size);
    if (D_0022213C != 0) {
        Light *light = &D_00264200[D_0022213C];

        if (moby->kind == 3) {
            light->shape = vector_of(vars->power, vars->power * 0.1f, vars->power * 0.75f, vars->power * 2.0f);
            light->place = moby->position;
            light->place = vu0_set_w(light->place, vu0_w_float(vars->power * 10.0f + 0.0001f));
        } else {
            light->shape = vector_of(vars->power * 0.1f, vars->power * 0.1f, vars->power, vars->power * 0.4f);
            light->place = moby->position;
            light->place = vu0_set_w(light->place, vu0_w_float(vars->power * 10.0f + 0.0001f));
        }
    }
    for (i = 0; i < 6; i++) {
        Beam *beam = vars->beams[i];
        vu0_q from, to;

        if (beam == 0 || beam->class_id != 0x2018 || beam->state == 0xFE || beam->state == 0xFD) {
            Vector point;
            vu0_q side;

            D_0039A970[i] = random_part() * 2.0f * 3.14159265f;
            D_0039A990[i] = random_part();
            D_0039A9B0[i] = D_00222130 & 1;
            if (moby->kind == 3) {
                if (D_0039A9B0[i]) {
                    side = b;
                    from = D_0039A930[0];
                    to = D_0039A930[1];
                } else {
                    side = a;
                    from = D_0039A950[0];
                    to = D_0039A950[1];
                }
                point.q = func_004756E0(from, to, D_0039A990[0]);
                vars->beams[i] = func_0044E100(D_002224A0, &point.q, &side, 2, 4, 1, D_003AB238, 0, 0, ((s32)(vars->power * 255.0f) << 24) | 0x3FFF1FFF);
            } else {
                vu0_q axis, way, line, at;
                s32 kind = func_00472590(2, 3);

                if (D_0039A9B0[i]) {
                    from = b;
                    to = d;
                } else {
                    from = a;
                    to = c;
                }
                way = vu0_sub_xyz(moby->position, from);
                line = vu0_sub_xyz(to, from);
                side = across(way, line, vars->power * 5.0f);
                unit_at(&axis, line);
                side = turned(side, axis, D_0039A970[i]);
                at = func_004756E0(from, to, D_0039A990[i]);
                side = vu0_add_xyz(side, at);
                point.q = at;
                vars->beams[i] = func_0044E100(D_002224A0, &point.q, &side, kind, 4, 1, D_003AB238, 0, 0, ((s32)(vars->power * 255.0f) << 24) | 0xFF4F4F);
            }
        } else {
            Vector point;
            vu0_q side, start;

            if (moby->kind == 3) {
                if (func_001633D0() & 1) {
                    start = a;
                    from = D_0039A950[0];
                    to = D_0039A950[1];
                } else {
                    from = D_0039A930[0];
                    start = b;
                    to = D_0039A930[1];
                }
                side = start;
                point.q = func_004756E0(from, to, D_0039A990[i]);
            } else {
                vu0_q axis, way, line, at;

                if (func_001633D0() & 1) {
                    from = b;
                    to = d;
                } else {
                    from = a;
                    to = c;
                }
                way = vu0_sub_xyz(moby->position, from);
                line = vu0_sub_xyz(to, from);
                side = across(way, line, vars->power * 5.0f);
                unit_at(&axis, line);
                side = turned(side, axis, D_0039A970[i]);
                at = func_004756E0(from, to, D_0039A990[i]);
                side = vu0_add_xyz(side, at);
                point.q = at;
            }
            calls->set_start(vars->beams[i], &side);
            calls->set_end(vars->beams[i], &point.q);
        }
    }
    D_00222130++;
}
