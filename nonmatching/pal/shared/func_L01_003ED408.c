/* cflags: @divpad -mvu0-use-vf0-vf9 */
/* PAL near miss. SIZE ours 2096 / disc 2084.
 * Check: python3 tools/check_func.py --version pal func_L01_003ED408 nonmatching/pal/shared/func_L01_003ED408.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    u64 regs[4];
} Quad;

typedef struct {
    u8 pad0000[0x2CD0];
    vu0_q eye;
} Hero;

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x14];
    Moby *from;
    f32 speed;
    f32 wave;
    f32 height;
    Hero *hero;
    f32 shift;
    s32 texture;
    u32 color;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
};

extern u8 D_L00_00222350[4];
extern u8 *D_00270AEC[];
extern u64 func_004495D8(s32, s32);
extern void func_0046D258(void *, s32, vu0_q *);
extern f32 func_00454208(f32, f32);
extern f32 func_00472F10(f32, f32);
extern vu0_q func_004784B8(f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_004536B8(const vu0_q *, s32, u32, s32, f32, f32, f32);
extern f32 func_004543B8(f32);
extern f32 func_00454140(f32);
extern f32 func_00454158(f32);
extern void func_0044E200(void *, Quad *, vu0_q *, s32);

/* v with a step of the given length in the direction of an angle on the ground plane. */
static __inline__ vu0_q head_for(vu0_q v, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_set_xyz(v, vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0)));
}

/* a x b in xyz, w from old. */
static __inline__ vu0_q cross_slot(vu0_q old, vu0_q a, vu0_q b) {
    vu0_q acc[1];

    __asm__("vopmula.xyz ACC, %1, %2" : "=m"(acc[0]) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %2, %3" : "+j"(old) : "m"(acc[0]), "j"(b), "j"(a));
    return old;
}

/* The vector at v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q weight = vu0_ones();
    vu0_q out, sum;
    vu0_q saved[1];
    s32 bits, q;

    vu0_resize_start(v, length, weight, out, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved);

    saved[1] = root;
    return vu0_read_x(root);
}

/* The angle on the ground plane from one point to another. */
static __inline__ f32 heading(const vu0_q *from, const vu0_q *to) {
    f32 x = vec_x(*from);
    f32 y = vec_y(*from);

    return func_00454208(vec_x(*to) - x, vec_y(*to) - y);
}

/* Draws a lightning arc in two layers from one object to a joint of another, and sparks where it starts. */
void func_L01_003ED408(Moby *moby) {
    if (moby != 0) {
        Vars *vars = moby->vars;

        if (vars != 0) {
            Quad quad;
            vu0_q target, at, velocity, end, side;
            vu0_q next, dir, up, view, across, shift;
            Hero *hero = vars->hero;
            s32 i, n, life;
            f32 width, yaw, size, speed, angle, rate, length, t, step, sway, sine, swing;
            u64 texture;
            u8 *spark;

            for (n = 3; n != -1; n--) {
            }
            vars->shift += 0.2f;
            if (vars->shift >= 3.0f) {
                vars->shift = 0.0f;
            }
            for (i = 0; i < 2; i++) {
                if (i == 1) {
                    vars->texture = 0xE;
                    vars->color = 0x3020FF20;
                    width = 0.11f;
                } else {
                    vars->texture = 0x45;
                    vars->color = 0x80208040;
                    width = 0.05f;
                }
                texture = func_004495D8(vars->texture, 1);
                quad.color[3] = vars->color;
                quad.color[2] = vars->color;
                quad.color[1] = vars->color;
                quad.color[0] = vars->color;
                quad.regs[1] = texture;
                quad.regs[2] = 0xFF9000000260;
                quad.regs[3] = 0xFF00000044;
                quad.regs[0] = 0;
                quad.uv[0][0] = vars->shift + 0.0f;
                quad.uv[0][1] = 0.0f;
                quad.uv[1][0] = vars->shift + 1.0f;
                quad.uv[1][1] = 0.0f;
                quad.uv[2][0] = vars->shift + 0.0f;
                quad.uv[2][1] = 1.0f;
                quad.uv[3][0] = vars->shift + 1.0f;
                quad.uv[3][1] = 1.0f;
                func_0046D258(moby, 1, &target);
                at = end = vars->from->pos;
                yaw = heading(&moby->pos, &hero->eye);
                life = func_00472F10(2.0f, 5.0f);
                func_004784B8(0.01f);
                size = func_00472EB8(0.4f, 0.6f);
                speed = func_00472EB8(4.5f, 6.0f);
                angle = func_00454328(yaw, func_00472F10(0.0f, 1.3962634f));
                rate = speed * 0.020000001f;
                velocity = head_for(velocity, angle, rate);
                speed = func_00472EB8(0.0f, 0.5f);
                velocity = vu0_set_z(velocity, vu0_float_x(speed * 0.020000001f));
                func_L00_0061AB40(&at, &velocity, (func_00472E70(15, 25) * 5 + 2) / 6, 0x40FF7F, life, 0x7F, 0x7F, size * 210000.0f, 2100.0f, 0.0064000003f, 6);
                life = -(life * 2);
                spark = func_L00_0061AB40(&at, &velocity, (func_00472E70(15, 25) * 5 + 2) / 6, 0xFF20, life, 0x30, 0x30, size * 3.0f * 210000.0f, 4200.0f, 0.0064000003f, 0);
                if (spark != 0) {
                    spark[2] = *D_00270AEC[0];
                }
                func_004536B8(&at, 0x31, 0x2F208040, 1, 0.25f, 0.125f, 0.0f);
                func_004536B8(&at, 0x31, 0x2F208040, 1, 0.4f, 0.124f, 0.0f);
                func_004536B8(&at, 0xB, 0x2F007F00, 1, 0.55f, 0.123f, 0.0f);
                dir = vu0_sub_xyz(target, at);
                length = length_of(dir);
                quad.v[0] = quad.v[2] = at;
                quad.v[0] = vu0_sub_z(quad.v[0], vu0_float_here(width));
                quad.v[2] = vu0_add_z(quad.v[2], vu0_float_here(width));
                up = vu0_sub_z(dir, vu0_const_x(0x3DCCCCCD));
                side = vu0_cross_xyz(dir, up, dir);
                up = cross_slot(up, side, dir);
                sway = func_00454140(func_004543B8(vars->speed));
                for (t = 0.0f; t < length;) {
                    step = 0.4f;
                    if (length - t < step) {
                        step = length - t;
                    }
                    t += step;
                    sine = func_00454158((angle = t * 3.1415927f) / length);
                    swing = func_00454158(func_004543B8(angle / vars->wave)) * sine * sway * vars->height;
                    dir = resize(dir, step);
                    next = vu0_add_xyz(end, dir);
                    end = next;
                    quad.v[1] = next;
                    quad.v[3] = next;
                    view = vu0_sub_xyz(hero->eye, next);
                    across = vu0_cross_xyz(view, dir, view);
                    across = resize(across, width);
                    quad.v[1] = vu0_add_xyz(quad.v[1], across);
                    quad.v[3] = vu0_sub_xyz(quad.v[3], across);
                    shift = side;
                    shift = resize(shift, swing);
                    quad.v[1] = vu0_add_xyz(quad.v[1], shift);
                    quad.v[3] = vu0_add_xyz(quad.v[3], shift);
                    func_0044E200(D_L00_00222350, &quad, 0, 1);
                    at = next;
                    quad.v[0] = quad.v[1];
                    quad.v[2] = quad.v[3];
                }
            }
        }
    }
}
