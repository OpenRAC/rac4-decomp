/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"

typedef struct {
    u8 pad0[0xF];
    u8 fF;
} Kind;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x64];
    Moby *f64;
    u8 pad68[0x33C - 0x68];
    Moby *f33C;
} Parts;

struct Moby {
    f32 f0[4];
    vu0_q f10;
    u8 pad20[4];
    Kind *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u16 f36;
    u8 pad38[0x76 - 0x38];
    u8 f76;
    u8 f77;
    f32 f78;
    f32 f7C;
    u8 pad80[0xAC - 0x80];
    Parts *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[0xE0 - 0xBE];
    vu0_q fE0;
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x250 - 0xB0];
    vu0_q f250;
    u8 pad260[0x2C8 - 0x260];
    f32 f2C8;
    u8 pad2CC[0x2E0 - 0x2CC];
    f32 f2E0;
    f32 f2E4;
    u8 pad2E8[0x2FE - 0x2E8];
    s16 f2FE;
    u8 pad300[0x1480 - 0x300];
    f32 f1480;
    f32 f1484;
    f32 f1488;
    s32 f148C;
    u8 pad1490[8];
    f32 f1498[4];
    u8 pad14A8[0x1C34 - 0x14A8];
    s32 f1C34;
    u8 pad1C38[0x22F0 - 0x1C38];
    Moby *f22F0;
    u8 pad22F4[0x25CC - 0x22F4];
    s32 f25CC;
    s32 f25D0;
    s32 f25D4;
    s32 f25D8;
    u8 pad25DC[0x2EF0 - 0x25DC];
    Moby *f2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    u8 f2F10;
} Hero;

extern struct { s32 v; } D_L00_0021E788;
extern vu0_q coll_hit_point[];
extern vu0_q shadow_offset[];
extern const f32 D_L00_002206E0[2];
extern const f32 D_L00_002206F0[2];
extern s32 D_00223220;
extern vu0_q func_004FF558(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00454208(f32, f32);
extern void func_L00_005E6028(Moby *, vu0_q *);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* The dot product of two vectors. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return sum[0];
}

/* A direction from its two angles. */
static __inline__ vu0_q direction_of(f32 yaw, f32 pitch) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;
    f32 sy, cy, sp, cp, x, y;

    lanes = vu0_call_c60(yaw, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(pitch, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sp = sc[0];
    cp = sc[1];
    x = cy * cp;
    y = sy * cp;
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(-sp));
}

/* Takes a held moby's shadow away. */
static __inline__ void hide_shadow(Moby *moby) {
    moby->f34 &= ~0x400;
    moby->f76 = 0;
}

/* Gives a held moby the shadow flags of the hero's body. */
static __inline__ void copy_flags(Hero *hero, Moby *moby) {
    moby->f34 &= ~0x400;
    moby->f36 &= ~0x40;
    moby->f34 |= hero->f2EF0->f34 & 0x400;
    moby->f36 |= hero->f2EF0->f36 & 0x40;
    moby->f76 = hero->f2EF0->f76;
    moby->f77 = hero->f2EF0->f77;
}

/* Gives all four probes the shadow's height. */
static __inline__ void keep_height(Hero *hero) {
    s32 i;

    for (i = 0; i < 4; i++) {
        hero->f1498[i] = hero->f1484;
    }
}

/* Puts the shadow at one height, for all four probes. */
static __inline__ void set_height(Hero *hero, f32 z, f32 range) {
    hero->f1484 = z;
    hero->f1488 = range;
    keep_height(hero);
}

/* Updates the shadow of the hero's body and of the weapon in his hand: which way it falls, and its height and depth. */
void func_L00_006B5540(Hero *hero) {
    Moby *gun, *part;
    vu0_q *down;
    f32 ground, centre, half, top, bottom, span;

    if (hero->f25D4 == 0x12 || hero->f25CC == 0x31 || hero->f25CC == 0x98 || hero->f25D4 == 3 || hero->f25D4 == 0xE
        || hero->f25CC == 0x7A || hero->f25CC == 0x7B || (hero->f25CC == 0x99 && hero->f25D8 == 0x7A)
        || (hero->f25CC == 0x66 && hero->f1C34 != 0)) {
        Moby *held;

        if (hero->f25D4 == 0x12) {
            hero->f1480 = 1.56f;
        }
        hero->f2EF0->f34 &= ~0x400;
        held = hero->f22F0;
        if (held != 0) {
            hide_shadow(held);
            if (held->fBC == 0x1094) {
                held = held->fAC->f64;
            } else if (held->fBC == 0x2106) {
                held = held->fAC->f33C;
            } else {
                return;
            }
            if (held != 0) {
                hide_shadow(held);
            }
        }
        return;
    }
    hero->f2EF0->f34 |= 0x400;
    if (D_L00_0021E788.v != 0 || (vu0_lane_z(hero->f2EF0->fE0) < 0.99f && hero->f25D4 != 0x11)) {
        vu0_q from, to;
        vu0_q back = vu0_const_x(0xBF800000);
        s32 hit;
        Moby *held;

        hero->f2EF0->f36 |= 0x40;
        hero->f2EF0->f77 = hero->f2F10 + 2;
        down = &shadow_offset[hero->f2EF0->f77];
        if (vu0_read_x(dot(*down, *down)) < 0.001f) {
            *down = vu0_scale_xyz(hero->f2EF0->fE0, back);
        }
        hit = 0;
        *down = func_004FF558(&D_00223220, *down, vu0_scale_xyz(hero->f2EF0->fE0, back), 0, 0.110597596f, 0.005235988f, 1);
        from = vu0_scale_xyz(*(vu0_q *)hero->f2EF0->f0, vu0_const_x(0x3A800000));
        to = vu0_add_xyz(from, vu0_scale_xyz(*down, vu0_const_x(0x41800000)));
        if (coll_test_line(&from, &to, 0x22, 0, 0)) {
            hit = 1;
            vu0_store_x(&hero->f2EF0->f78, dot(vu0_sub_xyz(hero->f2EF0->f10, coll_hit_point[0]), *down));
            hero->f2EF0->f7C = hero->f2EF0->f0[3] * 0.000244140625f;
        } else {
            hero->f2EF0->f34 &= ~0x400;
            hero->f2EF0->f36 &= ~0x40;
            hero->f2EF0->f78 = 0.0f;
            hero->f2EF0->f7C = 0.0f;
        }
        hero->f1480 = 1.56f;
        set_height(hero, vu0_lane_z(hero->fA0), 0.12f);
        held = hero->f22F0;
        if (held != 0 && held->f24->fF != 0) {
            copy_flags(hero, held);
            if (hit) {
                vu0_store_x(&held->f78, dot(vu0_sub_xyz(held->f10, coll_hit_point[0]), *down));
                held->f7C = held->f0[3] * 0.00048828125f;
            } else {
                held->f78 = 0.0f;
                held->f7C = 0.0f;
            }
            if (held->fBC == 0x1094) {
                held = held->fAC->f64;
                if (held != 0) {
                    copy_flags(hero, held);
                    if (hit) {
                        vu0_store_x(&held->f78, dot(vu0_sub_xyz(held->f10, coll_hit_point[0]), *down));
                        held->f7C = held->f0[3] * 0.00048828125f;
                        held->f7C = held->f7C < hero->f2EF0->f7C ? hero->f2EF0->f7C : held->f7C;
                    } else {
                        held->f78 = 0.0f;
                        held->f7C = 0.0f;
                    }
                }
            } else if (held->fBC == 0x2106) {
                held = held->fAC->f33C;
                if (held != 0) {
                    copy_flags(hero, held);
                    if (hit) {
                        vu0_store_x(&held->f78, dot(vu0_sub_xyz(held->f10, coll_hit_point[0]), *down));
                        held->f7C = held->f0[3] * 0.00048828125f;
                        held->f7C = held->f7C < hero->f2EF0->f7C ? hero->f2EF0->f7C : held->f7C;
                    } else {
                        held->f78 = 0.0f;
                        held->f7C = 0.0f;
                    }
                }
            }
        }
    } else {
        vu0_q light, from, to;
        f32 target, step, yaw;
        s32 i, steep;

        hero->f2EF0->f77 = hero->f2F10 + 2;
        hero->f2EF0->f36 &= ~0x40;
        target = 1.16f;
        if (hero->f2FE != 0 || hero->f25D4 == 4) {
            target = 1.56f;
        }
        step = func_00454370(target, hero->f1480);
        step = MIN(step, 0.052f);
        step = MAX(step, -0.052f);
        hero->f1480 = func_00454328(hero->f1480, step);
        func_L00_005E6028(hero->f2EF0, &light);
        yaw = func_00454208(vec_x(light), vec_y(light));
        light = vu0_set_xyz(light, direction_of(yaw, hero->f1480));
        shadow_offset[hero->f2EF0->f77] = light;
        ground = hero->f2C8;
        if (ground < 1.0f) {
            if (hero->f2E0 >= 1.0f) {
                ground = hero->f2E0;
            } else if (hero->f2E4 > 1.0f) {
                ground = hero->f2E4;
            } else {
                hero->f2EF0->f78 = 0.0f;
                hero->f2EF0->f7C = 0.0f;
                set_height(hero, vu0_lane_z(hero->fA0), 0.0f);
                return;
            }
        }
        steep = 0;
        if (fabs_asm(hero->f1480 - 1.56f) < 0.1f) {
            steep = 1;
        }
        if (!steep) {
            f32 size, high, low;
            f32 sc[2];
            s32 vf15;
            vu0_q lanes;
            f32 x, y, z, turn;

            hero->f148C = (hero->f148C + 1) & 3;
            size = hero->f2EF0->f0[3] * 0.0009765625f;
            from = hero->fA0;
            from = vu0_add_z(from, vu0_float_x(size));
            turn = func_00454328(yaw, D_L00_002206F0[hero->f148C]);
            lanes = vu0_call_c60(turn, vf15);
            sc[0] = vec_x(lanes);
            sc[1] = vec_x(__builtin_prot3w(lanes));
            x = sc[1] * 0.35f;
            y = sc[0] * 0.35f;
            z = D_L00_002206E0[hero->f148C] * size;
            x *= size;
            y *= size;
            from = vu0_add_xyz(from, vu0_join(vu0_xy_mixed(x, y), vu0_z_float_q(z)));
            to = vu0_resize_at(&light, (vec_z(from) - ground + 0.4f) / -vec_z(light));
            to = vu0_add_xyz(from, to);
            if (coll_test_line(&from, &to, 0x22, 0, 0)) {
                hero->f1498[hero->f148C] = vu0_lane_z(coll_hit_point[0]);
            } else {
                hero->f1498[hero->f148C] = ground;
            }
            high = ground;
            low = ground;
            for (i = 0; i < 4; i++) {
                f32 z = hero->f1498[i];

                if (z == 0.0f) {
                    continue;
                }
                if (z - ground > 4.0f) {
                    continue;
                }
                if (ground - z > 4.0f) {
                    continue;
                }
                low = fmin_asm(low, z);
                high = fmax_asm(high, z);
            }
            half = (high - low) * 0.5f + 0.12f;
            centre = (low + high) * 0.5f;
        } else {
            f32 flat = vu0_lane_z(hero->f250);

            flat = 1.0f - flat * flat;

            flat = MIN(flat, 1.0f);
            flat = MAX(flat, 0.0f);
            half = flat * 0.6f + 0.2f;
            centre = ground;
            keep_height(hero);
        }
        bottom = centre - half;
        hero->f1484 += (centre - hero->f1484) * 0.110597596f;
        hero->f1488 += (half - hero->f1488) * 0.110597596f;
        span = hero->f1484 - hero->f1488;
        if (bottom < span) {
            span = bottom;
        }
        top = hero->f1484 + hero->f1488;
        if (top < centre + half) {
            top = centre + half;
        }
        hero->f2EF0->f78 = (top + span) * 0.5f - vu0_lane_z(hero->f2EF0->f10);
        hero->f2EF0->f7C = (top - span) * 0.5f;
        if (hero->f2EF0->f7C > 1.0f) {
            hero->f2EF0->f7C = 1.0f;
        }
        gun = hero->f22F0;
        if (gun != 0 && gun->f24->fF != 0) {
            copy_flags(hero, gun);
            gun->f78 = hero->f2EF0->f78 + vu0_lane_z(hero->f2EF0->f10) - vu0_lane_z(gun->f10);
            gun->f7C = hero->f2EF0->f7C;
            if (gun->fBC == 0x1094) {
                part = gun->fAC->f64;
            } else if (gun->fBC == 0x2106) {
                part = gun->fAC->f33C;
            } else {
                return;
            }
            if (part != 0) {
                copy_flags(hero, part);
                part->f78 = hero->f2EF0->f78 + vu0_lane_z(hero->f2EF0->f10) - vu0_lane_z(part->f10);
                part->f7C = hero->f2EF0->f7C;
            }
        }
    }
}
