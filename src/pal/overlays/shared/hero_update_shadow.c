/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xF];
    u8 fF;
} MobyClassData;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x64];
    Moby *f64;
    u8 pad68[0x33C - 0x68];
    Moby *f33C;
} Parts;

struct Moby {
    f32 f0[4];
    vu0_q position;
    u8 pad20[4];
    MobyClassData *class_data;
    u8 pad28[0x34 - 0x28];
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x76 - 0x38];
    u8 f76;
    u8 shadow_slot;
    f32 shadow_depth;
    f32 f7C;
    u8 pad80[0xAC - 0x80];
    Parts *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0xE0 - 0xBE];
    vu0_q up_direction;
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x250 - 0xB0];
    vu0_q f250;
    u8 pad260[0x2C8 - 0x260];
    f32 ground_height;
    u8 pad2CC[0x2E0 - 0x2CC];
    f32 water_height;
    f32 f2E4;
    u8 pad2E8[0x2FE - 0x2E8];
    s16 airborne_frames;
    u8 pad300[0x1480 - 0x300];
    f32 shadow_light_pitch;
    f32 shadow_center_height;
    f32 shadow_half_depth;
    s32 shadow_probe_index;
    u8 pad1490[8];
    f32 shadow_probe_heights[4];
    u8 pad14A8[0x1C34 - 0x14A8];
    s32 teleport_pending;
    u8 pad1C38[0x22F0 - 0x1C38];
    Moby *weapon_moby;
    u8 pad22F4[0x25CC - 0x22F4];
    s32 state;
    s32 substate;
    s32 state_type;
    s32 previous_state;
    u8 pad25DC[0x2EF0 - 0x25DC];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    u8 f2F10;
} Hero;

extern struct { s32 v; } D_L00_0021E788;
extern vu0_q coll_hit_point[];
extern vu0_q shadow_offset[];
extern const f32 hero_shadow_depth_factors[2];
extern const f32 hero_shadow_turn_angles[2];
extern s32 D_00223220;
extern vu0_q vector_turn_toward(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern void get_moby_light_direction(Moby *, vu0_q *);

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
    moby->mode_flags &= ~0x400;
    moby->f76 = 0;
}

/* Gives a held moby the shadow flags of the hero's body. */
static __inline__ void copy_flags(Hero *hero, Moby *moby) {
    moby->mode_flags &= ~0x400;
    moby->f36 &= ~0x40;
    moby->mode_flags |= hero->moby->mode_flags & 0x400;
    moby->f36 |= hero->moby->f36 & 0x40;
    moby->f76 = hero->moby->f76;
    moby->shadow_slot = hero->moby->shadow_slot;
}

/* Gives all four probes the shadow's height. */
static __inline__ void keep_height(Hero *hero) {
    s32 i;

    for (i = 0; i < 4; i++) {
        hero->shadow_probe_heights[i] = hero->shadow_center_height;
    }
}

/* Puts the shadow at one height, for all four probes. */
static __inline__ void set_height(Hero *hero, f32 z, f32 range) {
    hero->shadow_center_height = z;
    hero->shadow_half_depth = range;
    keep_height(hero);
}

/* Updates the shadow of the hero's body and of the weapon in his hand: which way it falls, and its height and depth. */
void hero_update_shadow(Hero *hero) {
    Moby *gun, *part;
    vu0_q *down;
    f32 ground, centre, half, top, bottom, span;

    if (hero->state_type == 0x12 || hero->state == 0x31 || hero->state == 0x98 || hero->state_type == 3 || hero->state_type == 0xE
        || hero->state == 0x7A || hero->state == 0x7B || (hero->state == 0x99 && hero->previous_state == 0x7A)
        || (hero->state == 0x66 && hero->teleport_pending != 0)) {
        Moby *held;

        if (hero->state_type == 0x12) {
            hero->shadow_light_pitch = 1.56f;
        }
        hero->moby->mode_flags &= ~0x400;
        held = hero->weapon_moby;
        if (held != 0) {
            hide_shadow(held);
            if (held->class_id == 0x1094) {
                held = held->pvars->f64;
            } else if (held->class_id == 0x2106) {
                held = held->pvars->f33C;
            } else {
                return;
            }
            if (held != 0) {
                hide_shadow(held);
            }
        }
        return;
    }
    hero->moby->mode_flags |= 0x400;
    if (D_L00_0021E788.v != 0 || (vu0_lane_z(hero->moby->up_direction) < 0.99f && hero->state_type != 0x11)) {
        vu0_q from, to;
        vu0_q back = vu0_const_x(0xBF800000);
        s32 hit;
        Moby *held;

        hero->moby->f36 |= 0x40;
        hero->moby->shadow_slot = hero->f2F10 + 2;
        down = &shadow_offset[hero->moby->shadow_slot];
        if (vu0_read_x(dot(*down, *down)) < 0.001f) {
            *down = vu0_scale_xyz(hero->moby->up_direction, back);
        }
        hit = 0;
        *down = vector_turn_toward(&D_00223220, *down, vu0_scale_xyz(hero->moby->up_direction, back), 0, 0.110597596f, 0.005235988f, 1);
        from = vu0_scale_xyz(*(vu0_q *)hero->moby->f0, vu0_const_x(0x3A800000));
        to = vu0_add_xyz(from, vu0_scale_xyz(*down, vu0_const_x(0x41800000)));
        if (coll_test_line(&from, &to, 0x22, 0, 0)) {
            hit = 1;
            vu0_store_x(&hero->moby->shadow_depth, dot(vu0_sub_xyz(hero->moby->position, coll_hit_point[0]), *down));
            hero->moby->f7C = hero->moby->f0[3] * 0.000244140625f;
        } else {
            hero->moby->mode_flags &= ~0x400;
            hero->moby->f36 &= ~0x40;
            hero->moby->shadow_depth = 0.0f;
            hero->moby->f7C = 0.0f;
        }
        hero->shadow_light_pitch = 1.56f;
        set_height(hero, vu0_lane_z(hero->position), 0.12f);
        held = hero->weapon_moby;
        if (held != 0 && held->class_data->fF != 0) {
            copy_flags(hero, held);
            if (hit) {
                vu0_store_x(&held->shadow_depth, dot(vu0_sub_xyz(held->position, coll_hit_point[0]), *down));
                held->f7C = held->f0[3] * 0.00048828125f;
            } else {
                held->shadow_depth = 0.0f;
                held->f7C = 0.0f;
            }
            if (held->class_id == 0x1094) {
                held = held->pvars->f64;
                if (held != 0) {
                    copy_flags(hero, held);
                    if (hit) {
                        vu0_store_x(&held->shadow_depth, dot(vu0_sub_xyz(held->position, coll_hit_point[0]), *down));
                        held->f7C = held->f0[3] * 0.00048828125f;
                        held->f7C = held->f7C < hero->moby->f7C ? hero->moby->f7C : held->f7C;
                    } else {
                        held->shadow_depth = 0.0f;
                        held->f7C = 0.0f;
                    }
                }
            } else if (held->class_id == 0x2106) {
                held = held->pvars->f33C;
                if (held != 0) {
                    copy_flags(hero, held);
                    if (hit) {
                        vu0_store_x(&held->shadow_depth, dot(vu0_sub_xyz(held->position, coll_hit_point[0]), *down));
                        held->f7C = held->f0[3] * 0.00048828125f;
                        held->f7C = held->f7C < hero->moby->f7C ? hero->moby->f7C : held->f7C;
                    } else {
                        held->shadow_depth = 0.0f;
                        held->f7C = 0.0f;
                    }
                }
            }
        }
    } else {
        vu0_q light, from, to;
        f32 target, step, yaw;
        s32 i, steep;

        hero->moby->shadow_slot = hero->f2F10 + 2;
        hero->moby->f36 &= ~0x40;
        target = 1.16f;
        if (hero->airborne_frames != 0 || hero->state_type == 4) {
            target = 1.56f;
        }
        step = angle_sub_pal(target, hero->shadow_light_pitch);
        step = MIN(step, 0.052f);
        step = MAX(step, -0.052f);
        hero->shadow_light_pitch = angle_add_pal(hero->shadow_light_pitch, step);
        get_moby_light_direction(hero->moby, &light);
        yaw = math_atan2_pal(vec_x(light), vec_y(light));
        light = vu0_set_xyz(light, direction_of(yaw, hero->shadow_light_pitch));
        shadow_offset[hero->moby->shadow_slot] = light;
        ground = hero->ground_height;
        if (ground < 1.0f) {
            if (hero->water_height >= 1.0f) {
                ground = hero->water_height;
            } else if (hero->f2E4 > 1.0f) {
                ground = hero->f2E4;
            } else {
                hero->moby->shadow_depth = 0.0f;
                hero->moby->f7C = 0.0f;
                set_height(hero, vu0_lane_z(hero->position), 0.0f);
                return;
            }
        }
        steep = 0;
        if (fabs_asm(hero->shadow_light_pitch - 1.56f) < 0.1f) {
            steep = 1;
        }
        if (!steep) {
            f32 size, high, low;
            f32 sc[2];
            s32 vf15;
            vu0_q lanes;
            f32 x, y, z, turn;

            hero->shadow_probe_index = (hero->shadow_probe_index + 1) & 3;
            size = hero->moby->f0[3] * 0.0009765625f;
            from = hero->position;
            from = vu0_add_z(from, vu0_float_x(size));
            turn = angle_add_pal(yaw, hero_shadow_turn_angles[hero->shadow_probe_index]);
            lanes = vu0_call_c60(turn, vf15);
            sc[0] = vec_x(lanes);
            sc[1] = vec_x(__builtin_prot3w(lanes));
            x = sc[1] * 0.35f;
            y = sc[0] * 0.35f;
            z = hero_shadow_depth_factors[hero->shadow_probe_index] * size;
            x *= size;
            y *= size;
            from = vu0_add_xyz(from, vu0_join(vu0_xy_mixed(x, y), vu0_z_float_q(z)));
            to = vu0_resize_at(&light, (vec_z(from) - ground + 0.4f) / -vec_z(light));
            to = vu0_add_xyz(from, to);
            if (coll_test_line(&from, &to, 0x22, 0, 0)) {
                hero->shadow_probe_heights[hero->shadow_probe_index] = vu0_lane_z(coll_hit_point[0]);
            } else {
                hero->shadow_probe_heights[hero->shadow_probe_index] = ground;
            }
            high = ground;
            low = ground;
            for (i = 0; i < 4; i++) {
                f32 z = hero->shadow_probe_heights[i];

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
        hero->shadow_center_height += (centre - hero->shadow_center_height) * 0.110597596f;
        hero->shadow_half_depth += (half - hero->shadow_half_depth) * 0.110597596f;
        span = hero->shadow_center_height - hero->shadow_half_depth;
        if (bottom < span) {
            span = bottom;
        }
        top = hero->shadow_center_height + hero->shadow_half_depth;
        if (top < centre + half) {
            top = centre + half;
        }
        hero->moby->shadow_depth = (top + span) * 0.5f - vu0_lane_z(hero->moby->position);
        hero->moby->f7C = (top - span) * 0.5f;
        if (hero->moby->f7C > 1.0f) {
            hero->moby->f7C = 1.0f;
        }
        gun = hero->weapon_moby;
        if (gun != 0 && gun->class_data->fF != 0) {
            copy_flags(hero, gun);
            gun->shadow_depth = hero->moby->shadow_depth + vu0_lane_z(hero->moby->position) - vu0_lane_z(gun->position);
            gun->f7C = hero->moby->f7C;
            if (gun->class_id == 0x1094) {
                part = gun->pvars->f64;
            } else if (gun->class_id == 0x2106) {
                part = gun->pvars->f33C;
            } else {
                return;
            }
            if (part != 0) {
                copy_flags(hero, part);
                part->shadow_depth = hero->moby->shadow_depth + vu0_lane_z(hero->moby->position) - vu0_lane_z(part->position);
                part->f7C = hero->moby->f7C;
            }
        }
    }
}
