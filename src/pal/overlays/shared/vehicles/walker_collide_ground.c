/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/levels.h"

typedef struct Rider {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xBC - 0x21];
    s16 fBC;
} Rider;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xB8 - 0x21];
    Rider *fB8;
    u8 padBC[0xE0 - 0xBC];
    vu0_q fE0;
} Moby;

typedef struct {
    u8 pad0[0x2F0];
    f32 f2F0;
} Motion;

typedef struct {
    u8 pad0[8];
    Motion *(*f8)(Rider *);
    u8 padC[0x40 - 0xC];
    vu0_q *(*f40)(Rider *);
} Calls;

typedef struct {
    u8 pad0[0x1C];
    s16 surface_kind;
    u8 pad1E[0x4C - 0x1E];
    Calls *vehicle_ops;
    u8 pad50[0xC8 - 0x50];
    s16 foot_surface[4];
    u8 padD0[0x2B0 - 0xD0];
    u8 foot_planted[4];
    u8 pad2B4[0x400 - 0x2B4];
    vu0_q surface_normal;
} Vars;

typedef struct {
    vu0_q q;
} Point;

extern vu0_q D_00239860[];
extern s32 func_00444D38(vu0_q *, f32, s32);
extern s32 func_004426C8(vu0_q *, f32, s32, s32);
extern s32 func_00445AB0(void);
extern s32 func_L01_004F5238(s32);
extern s32 func_L01_004F1DD0(vu0_q, vu0_q);

static __inline__ s32 count_set(Vars *vars) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (vars->foot_planted[i]) {
            count++;
        }
    }
    return count;
}

static __inline__ vu0_q unit_at(const vu0_q *v) {
    vu0_q r = *v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q less(const vu0_q *a, vu0_q b) {
    return vu0_sub_xyz(*a, b);
}

static __inline__ vu0_q square_length(vu0_q v) {
    vu0_q saved[2];

    saved[0] = vu0_reduce_xyz(vu0_square(v), vu0_ones());
    return saved[0];
}

static __inline__ vu0_q zero_pair(void) {
    vu0_q pair = vu0_pair_const_q(0, 0);

    return pcpyld_asm(pair, pair);
}

static __inline__ vu0_q fifth_of(const vu0_q *v) {
    vu0_q fifth = vu0_const_x(0x3E1B1459);
    vu0_q r = *v;

    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(r) : "j"(fifth));
    return r;
}

static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    saved[0] = vu0_reduce_xyz(vu0_mul(a, b), vu0_ones());
    return saved[0];
}

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(squares, vu0_ones()), saved, squares);
}

static __inline__ vu0_q up_axis(void) {
    vu0_q saved[2];

    saved[0] = vu0_rotated_axis();
    return saved[0];
}

static __inline__ vu0_q below(vu0_q v) {
    return vu0_sub_z(v, vu0_const_x(0x41000000));
}

/* Pushes a ridden moby out of the ground it touches, slows it along the surface, and records the kind and normal of that ground. */
s32 walker_collide_ground(Moby *moby, Vars *vars) {
    Point place;
    Rider *rider = moby->fB8;
    Calls *calls = vars->vehicle_ops;
    s32 touched = 0;
    s32 water = 0;
    Motion *motion;
    vu0_q offset;
    s32 found = 0;
    vu0_q *velocity;
    s32 i;

    motion = calls->f8(rider);
    velocity = calls->f40(rider);
    offset = moby->fE0;
    offset = vu0_scale_xyz(offset, vu0_const_x(0x3F59999A));
    for (i = 0; i < 4; i++) {
        s32 hit;

        place.q = vu0_add_xyz(moby->f10, offset);
        if (moby->fB8->fBC != 0x2722 && func_00444D38(&place.q, 1.5f, 0)) {
            vars->surface_kind = 12;
            water = hit = 1;
            found = 1;
            vars->surface_normal = unit_at(&D_00239860[2]);
        } else {
            hit = func_004426C8(&place.q, 1.5f, 6, 0);
            if (!hit) {
                hit = func_004426C8(&place.q, 1.0f, 5, 0) != 0;
            }
        }
        if (!hit) {
            break;
        }
        {
            s32 kind = func_00445AB0();
            vu0_q away;
            f32 push;

            touched = 1;
            if (func_L01_004F5238(kind)) {
                vars->surface_kind = kind;
                found = 1;
                vars->surface_normal = unit_at(&D_00239860[2]);
            }
            moby->f10 = less(&D_00239860[1], offset);
            away = vu0_sub_xyz(D_00239860[0], moby->f10);
            vu0_normalize(&away);
            push = vu0_read_x(dot(away, *velocity)) * 0.120000005f;
            *velocity = vu0_sub_xyz(*velocity, vu0_scale_xyz(away, vu0_float_x(push)));
            if (moby->f20 == 3) {
                continue;
            }
            if (rider->f20 != 2 && rider->f20 != 5) {
                continue;
            }
            if (count_set(vars) < 3) {
                continue;
            }
            if (vu0_lane_z(away) < -0.6f) {
                if (vu0_read_x(square_length(*velocity)) < 0.00040000005f) {
                    if (vec_z(*velocity) > 0.0f) {
                        *velocity = vu0_set_xy(*velocity, zero_pair());
                    } else {
                        qzero_r(velocity);
                    }
                } else {
                    vu0_q part = fifth_of(velocity);
                    vu0_q old = *velocity;

                    if (vec_z(part) > 0.0f) {
                        part = vu0_set_z(part, vu0_const_x(0));
                    }
                    *velocity = vu0_sub_xyz(old, part);
                }
            }
        }
    }
    if (motion) {
        vu0_store_x(&motion->f2F0, length(*velocity));
    }
    if (moby->fB8->fBC == 0x2722) {
        vars->surface_kind = -1;
        vars->surface_normal = up_axis();
    } else if (!water && !found) {
        vu0_q base = vu0_add_xyz(moby->f10, offset);

        if (func_L01_004F1DD0(base, below(base))) {
            vars->surface_kind = func_00445AB0();
            vars->surface_normal = unit_at(&D_00239860[2]);
        } else {
            vars->surface_kind = -1;
            vars->surface_normal = up_axis();
        }
        if (!func_L01_004F5238(vars->surface_kind)) {
            s32 count = 0;
            s32 j;

            for (j = 0; j < 4; j++) {
                if (func_L01_004F5238(vars->foot_surface[j])) {
                    count++;
                }
            }
            if (count > 0) {
                vars->surface_kind = 12;
            }
        }
    }
    return touched;
}
