/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 12/1952 (12 words differ).
 * Check: python3 tools/check_func.py --version pal func_L05_00466A98 nonmatching/pal/shared/func_L05_00466A98.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
typedef struct {
    u8 p0[0x10];
    u8 *f10;
} Class;
typedef struct {
    u8 p0[0x10];
    vu0_q f10;
    u8 p20[4];
    Class *f24;
    u8 p28[0x98 - 0x28];
    u8 *f98;
    u8 p9C[0xAC - 0x9C];
    struct Vars *vars;
    u8 pB0[0xBC - 0xB0];
    s16 fBC;
    u8 pBE[2];
    vu0_q fC0[3];
    u8 pF0[0x10];
} Moby;
typedef struct {
    u8 p0[0x2B8];
    s32 f2B8;
    s32 f2BC;
} Driver;
typedef struct Vars {
    u8 p0[0x170];
    Driver *f170;
    u8 p174[8];
    f32 f17C;
    u8 p180[8];
    s32 f188[18];
    s32 f1D0;
    u8 p1D4[0x22C - 0x1D4];
    f32 f22C;
    u8 p230[0x2A0 - 0x230];
    vu0_q f2A0;
} Vars;

typedef struct {
    u8 p0[0x18];
    Moby *f18;
    u8 p1C[0x30 - 0x1C];
    vu0_q f30;
    vu0_q f40;
} Hit;

typedef struct {
    u8 p0[9];
    u8 f9;
} Rules;

typedef struct {
    Rules *f0;
} Game;

extern Game D_0021E078;
typedef struct {
    u8 *f0;
} Mobys;

extern Mobys D_002214F4;
extern Hit D_00239840;
extern vu0_q D_00239870;
extern s32 func_004426C8(vu0_q *, s32, void *, f32);
extern s32 func_00444D38(vu0_q *, s32, f32);
extern f32 func_004750F0(vu0_q, vu0_q, s32, void *, f32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_L05_00466628(Moby *, Vars *);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ Moby *moby_at(s32 index) {
    return (Moby *)(D_002214F4.f0 + (index << 8));
}

static __inline__ vu0_q half(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x3F000000));
}

static __inline__ vu0_q half_up(const vu0_q *rows) {
    return half(rows[2]);
}

static __inline__ vu0_q unit_at(const vu0_q *v) {
    vu0_q unit = *v;

    vu0_normalize(&unit);
    return unit;
}

static __inline__ vu0_q level(vu0_q v) {
    return vu0_set_z(v, vu0_const_x(0));
}

static __inline__ s32 is_floor(vu0_q normal, Vars *vars) {
    s32 floor = 0;

    if (vec_z(normal) > 0.8f && vu0_lane_z(vars->f2A0) < 0.0f) {
        floor = 1;
    }
    return floor;
}

static __inline__ s64 is_stopped(Vars *vars) {
    s64 stopped = 0;

    if (vec_z(vars->f2A0) < 0.0f) {
        if (D_00239840.f18 == 0 || D_00239840.f18->fBC == 0x10C6 || D_00239840.f18->fBC == 0x1A47) {
            stopped = 1;
        }
    }
    return stopped;
}

#define VU0_LIMIT(name, op)                                        \
    static __inline__ vu0_q name(vu0_q v, vu0_q limit) {           \
        __asm__(op " %0, %0, %1x" : "+j"(v) : "j"(limit));         \
        return v;                                                  \
    }
VU0_LIMIT(max_x, "vmaxx.x")
VU0_LIMIT(min_x, "vminix.x")
VU0_LIMIT(max_y, "vmaxx.y")
VU0_LIMIT(min_y, "vminix.y")
VU0_LIMIT(max_z, "vmaxx.z")
VU0_LIMIT(min_z, "vminix.z")

/* Moves a vehicle by its speed: slides it along what it hits, takes off the part of the speed that runs into it, pushes
 * it out of walls and keeps it inside the level. Returns 1 if it came down on something it bounces from.
 *
 * `step` and `lifted` serve twice: the vehicle is raised for the traces and set down again. */
s32 func_L05_00466A98(Moby *moby) {
    Vars *vars = moby->vars;
    s32 landed;
    vu0_q next, last, normal, delta, lifted, step;
    s32 sounded;
    s32 retries = 0;
    s32 flag = 0;
    s32 all;
    s32 *slots;
    s32 floor, tries, i;
    f32 fraction, impact;

    landed = 0;
    vars->f22C = 0.0f;
    all = 1;
    sounded = 0;
    if (D_0021E078.f0 != 0 && D_0021E078.f0->f9 == 0) {
        all = 0;
    }
    slots = vars->f188;
    for (i = 0; i < 18; i++) {
        if (slots[i] != -1) {
            Moby *part = moby_at(slots[i]);

            if (all || part->fBC != 0x10C6) {
                part->f98 = part->f24->f10;
            }
        }
    }
    if (vars->f1D0 != -1) {
        func_L05_00466628(moby, vars);
    }
    {
        const vu0_q *axes = moby->fC0;

        step = axes[2];
        lifted = vu0_add_xyz(moby->f10, half(step));
        next = vu0_add_xyz(lifted, vars->f2A0);
        moby->f10 = lifted;
    }
    delta = vu0_sub_xyz(next, lifted);
    floor = 0;
again:
    fraction = func_004750F0(moby->f10, next, 0x10004, moby, 2.5f);
    if (0.0f <= fraction && fraction < 1.0f) {
    hit:
        normal = unit_at(&D_00239840.f40);
        moby->f10 = vu0_add_xyz(moby->f10, vu0_scale_xyz(normal, vu0_const_x(0x3C03126F)));
        if (is_floor(normal, vars)) {
            floor = 1;
        }
        if (fraction == 0.0f) {
            if (retries == 0 || (retries < 3 && dot(last, normal) > 0.0f)) {
                last = normal;
                flag = 0;
                retries++;
                goto again;
            }
        }
        impact = dot(delta, normal) * -1.01f;
        if (!sounded && impact > 0.20000002f) {
            func_004E2EF0(6, 0, moby);
            sounded = 1;
        }
        vars->f2A0 = vu0_add_xyz(vars->f2A0, vu0_scale_xyz(normal, vu0_float_x(impact)));
        delta = vu0_scale_xyz(delta, vu0_float_x(fraction));
        moby->f10 = vu0_add_xyz(moby->f10, delta);
        if (vars->f170 != 0 && D_00239840.f18 != 0 && vars->f170->f2B8 == 0 && vars->f170->f2BC == 0
            && (D_00239840.f18->fBC == 0x10C6 || D_00239840.f18->fBC == 0x1A47)) {
            vu0_q side = vu0_cross_xyz(D_00239840.f40, moby->fC0[0], D_00239840.f40);

            if (vec_z(side) > 0.0f) {
                side = vu0_scale_xyz(side, vu0_const_x(0xBD20902E));
            } else {
                side = vu0_scale_xyz(side, vu0_const_x(0x3D20902E));
            }
            vars->f2A0 = vu0_add_xyz(vars->f2A0, side);
            vars->f2A0 = vu0_sub_z(vars->f2A0, vu0_const_x(0x3C40AD05));
        }
        if (is_stopped(vars) & 0xFF) {
            vars->f2A0 = level(vars->f2A0);
        }
        if (D_00239840.f18 != 0 && D_00239840.f18->fBC == 0x1981) {
            if (vec_z(vars->f2A0) <= 0.0f) {
                if (vars->f170->f2B8 != 0) {
                    vars->f2A0 = level(vars->f2A0);
                } else {
                    qzero_r(&vars->f2A0);
                }
            }
            landed = 1;
            vars->f22C = vu0_lane_z(moby->f10) - 2.5f;
        }
        if (floor && vec_z(vars->f2A0) < 0.0f) {
            vars->f2A0 = level(vars->f2A0);
        }
        if (flag == 0) {
            delta = vu0_scale_xyz(vars->f2A0, vu0_float_x(1.0f - fraction));
            fraction = func_004750F0(moby->f10, vu0_add_xyz(moby->f10, delta), 0x10004, moby, 2.5f);
            if (fraction < 1.0f) {
                if (0.0f <= fraction) {
                    flag = 1;
                    goto hit;
                }
            } else {
                moby->f10 = vu0_add_xyz(moby->f10, delta);
            }
        }
    } else {
        moby->f10 = vu0_add_xyz(moby->f10, delta);
    }
    for (tries = 0; tries < 4; tries++) {
        s32 moved = 0;

        if (func_004426C8(&moby->f10, 4, moby, 2.5f)) {
            moby->f10 = D_00239870;
            moved = 1;
        }
        if (func_00444D38(&moby->f10, 0, 2.5f)) {
            moby->f10 = D_00239870;
            moved = 1;
        }
        if (moved == 0) {
            break;
        }
    }
    lifted = moby->f10;
    step = half_up(moby->fC0);
    moby->f10 = vu0_sub_xyz(lifted, step);
    moby->f10 = max_x(moby->f10, vu0_lit_x(10.0f));
    moby->f10 = min_x(moby->f10, vu0_lit_x(1013.0f));
    moby->f10 = max_y(moby->f10, vu0_lit_x(10.0f));
    moby->f10 = min_y(moby->f10, vu0_lit_x(1013.0f));
    moby->f10 = max_z(moby->f10, vu0_lit_x(10.0f));
    moby->f10 = min_z(moby->f10, vu0_lit_x(1013.0f));
    for (i = 0; i < 18; i++) {
        if (slots[i] != -1) {
            Moby *part = moby_at(slots[i]);

            if (all || part->fBC != 0x10C6) {
                part->f98 = 0;
            }
        }
    }
    if (vars->f1D0 != -1) {
        func_L05_00466628(moby, vars);
    }
    vars->f17C = vu0_lane_z(moby->f10);
    return landed;
}
