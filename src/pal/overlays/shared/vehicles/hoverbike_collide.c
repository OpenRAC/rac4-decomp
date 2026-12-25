/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 -fno-rerun-loop-opt */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct {
    f32 f0;
    s32 f4;
    u8 p8[0x10];
    s32 f18;
    u8 p1C[8];
    s16 f24;
    u8 p26[4];
    s16 f2A;
} Health;

typedef struct {
    u64 f0;
    u8 p8[8];
    s32 f10;
    u8 p14[0x2C];
    u8 f40[5];
    u8 f45;
    u8 f46;
    u8 f47;
} MobyClass;

typedef struct {
    u8 p0[0x10];
    vu0_q f10;
    u8 f20;
    u8 p21[3];
    MobyClass *f24;
    u8 p28[0x98 - 0x28];
    s32 f98;
    u8 p9C[0xBC - 0x9C];
    s16 fBC;
    u8 pBE[2];
    vu0_q fC0[3];
} Moby;

typedef struct {
    u8 p0[0x250];
    vu0_q velocity;
    u8 p260[0x58];
    void *hero;
    u8 p2BC[0x1C];
    s32 f2D8;
    u8 p2DC[0x5C];
    f32 damage_scale;
} Vars;

typedef struct {
    u8 p0[0x170];
    Vars *vehicle;
    u8 p174[0x8E];
    u8 hit_hazard;
} Vehicle;

typedef struct {
    u8 p0[0x14];
    f32 ram_speed_min;
    f32 ram_speed_max;
} Speeds;

f32 hoverbike_bounce = 1.25f;
f32 hoverbike_wall_bounce_max = 1.1f;
extern vu0_q hoverbike_collision_corners[8];
vu0_q *D_002221EC = hoverbike_collision_corners;
extern u8 D_0021DEBE;
extern s32 D_0021E774;
extern Moby *D_0023EFD8[];
extern vu0_q D_0023EFE0;
extern vu0_q D_0023EFF0;
extern f32 hoverbike_corner_radii[8];
extern Speeds hoverbike_tuning;
extern s32 func_L02_004C75E0(vu0_q, vu0_q);
extern s32 func_L02_004C74E8(s32);
extern s32 func_L02_004C7538(s32);
extern s32 func_L02_004C7578(s32);
extern s32 func_00444D38(vu0_q *, s32, f32);
extern s32 func_004426C8(vu0_q *, f32, s32, void *);
extern s32 func_00445AB0(void);
extern void func_00519010(void *);
extern void func_0053E0A0(void *, u32, u16, s32);
extern f32 func_00475FB0(f32, f32, f32);
extern s32 lerp_int(s32, s32, f32);
extern void func_00474E58(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern s32 func_00478000(Moby *);
extern s32 func_L01_00595A80(Moby *);
extern Health *func_00476F70(Moby *);
extern void func_L00_005EAF80(Moby *, Moby *, s32, vu0_q, f32);
extern s32 func_00511D80(Moby *);
extern f32 func_00472EB8(f32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 particle_spawn_tailed_streak(vu0_q *, vu0_q *, f32, s32, s32, f32, f32, f32);
extern s32 func_004E2EF0(s32, s32, Moby *);

static __inline__ f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return b > a ? b : a;
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ f32 length_flat(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Takes the part of a way that runs along a normal: returns the normal scaled to that part times factor, and the part itself in *along.
 * whole is 1 at the call. */
static __inline__ vu0_q part_along(vu0_q normal, vu0_q way, f32 factor, f32 *along, s32 whole) {
    vu0_q saved[2];
    vu0_q out, r, sum, scale;
    s32 acc, state;

    saved[0] = vu0_sum_acc(vu0_mul(normal, way), vu0_ones(), acc);
    *along = vu0_read_x(saved[0]);
    /*
     * FAKEMATCH: a test that leaves no code. Its label ends cse1's block, so cse1 does not join the ones of the dot product above with
     * the ones of the resize below, and loop.c keeps the two in stack slots of their own, as on the disc (0xA0 and 0x80).
     */
    if (whole) {
        scale = vu0_word_x(vu0_word(*along * factor));
    } else {
        scale = 0;
    }
    sum = vu0_sum_acc(vu0_mul(normal, normal), vu0_ones(), acc);
    r = normal;
    vu0_rsqrt_by(scale, sum, state);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        vu0_resize_product(out, r, state);
    } else {
        out = normal;
        vu0_clear_done(out, state);
    }
    return out;
}

static __inline__ void push_by(vu0_q *place, vu0_q way) {
    *place = vu0_sub_xyz(*place, way);
}

static __inline__ vu0_q push_to(const vu0_q *axes, vu0_q way) {
    vu0_q push;

    if (dot(way, axes[1]) > 0.0f) {
        push = vu0_scale_xyz(axes[1], vu0_const_x(0x3DCCCCCD));
    } else {
        push = vu0_scale_xyz(axes[1], vu0_const_x(0xBDCCCCCD));
    }
    return push;
}

static __inline__ f32 spring(Moby *moby, f32 damage, f32 bounce) {
    Health *health = func_00476F70(moby);

    if (health) {
        if (health->f4 <= damage) {
            bounce = 0.25f;
        } else if (health->f0 <= damage) {
            bounce = 0.75f;
        }
    }
    return bounce;
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

static __inline__ f32 clamped(f32 x, f32 low, f32 high) {
    return larger(smaller(x, high), low);
}

static __inline__ vu0_q random_vector(f32 low, f32 high) {
    f32 x = func_00472EB8(low, high);
    f32 y = func_00472EB8(low, high);
    f32 z = func_00472EB8(low, high);

    return vu0_join(vu0_xy_mixed(x, y), vu0_z_float_q(z));
}

static __inline__ s32 leans(vu0_q normal, f32 bounce) {
    return vec_z(normal) > -0.6f && bounce > 1.01f;
}

/* Tests the eight corners of a hoverbike against the world and the objects round it: pushes it out of what it touches,
 * hurts the object it runs into, turns its speed away from the surface and throws sparks. Returns whether it touched
 * anything. */
s32 hoverbike_collide(Moby *moby, Vehicle *bike_vars) {
    Vars *vars = bike_vars->vehicle;
    s32 pass, hit;
    s32 touched = 0;
    s32 hazard_hit = 0;
    s32 i;
    vu0_q part;

    moby->f98 = 0;
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < 8; i++) {
            vu0_q point = vu0_turn_point(D_002221EC[i], moby->fC0, moby->f10);
            s32 kind;

            if (pass == 1 && func_L02_004C75E0(moby->f10, point)) {
                part = point;
                part = vu0_sub_xyz(part, D_0023EFE0);
                part = vu0_scale_xyz(part, vu0_const_x(0x3F8CCCCD));
                push_by(&moby->f10, part);
                point = vu0_turn_point(D_002221EC[i], moby->fC0, moby->f10);
            }
            if (func_00444D38(&point, 0, hoverbike_corner_radii[i])) {
                kind = 12;
                hit = 1;
            } else {
                hit = func_004426C8(&point, hoverbike_corner_radii[i], 4, moby) != 0;
                kind = func_00445AB0();
            }
            if (hit) {
                s32 whole;
                f32 speed, bounce, along, high, low, rise;
                vu0_q normal, slide;
                s32 soft;

                if (pass == 0) {
                    break;
                }
                bounce = hoverbike_bounce;
                speed = length_of(vars->velocity);
                soft = func_L02_004C74E8(kind);
                if (soft) {
                    bounce = 1.01f;
                }
                if (func_L02_004C7538(kind)) {
                    bounce = 0.75f;
                    if (!hazard_hit) {
                        s32 loud;

                        hazard_hit = 1;
                        loud = vars->f2D8 & 4 ? hazard_hit : 0;
                        if (vars->hero) {
                            func_00519010(vars->hero);
                        }
                        bike_vars->hit_hazard = hazard_hit;
                        if (loud) {
                            func_0053E0A0(vars, 0xFFFFFFFF, 13, -1);
                        }
                    }
                } else {
                    Moby *other = D_0023EFD8[0];

                    if (other) {
                        s32 flags = 0x800;
                        f32 damage;
                        vu0_q push;

                        if (D_0021E774 != 1 && D_0021DEBE) {
                            flags = 0xC00;
                        }
                        damage = (length_of(vars->velocity) - hoverbike_tuning.ram_speed_min) / (hoverbike_tuning.ram_speed_max - hoverbike_tuning.ram_speed_min);
                        damage = smaller(damage, 1.0f);
                        damage = larger(damage, 0.0f);
                        damage = func_00475FB0(2.0f, 20.0f, damage) * vars->damage_scale;
                        push = push_to(moby->fC0, vu0_sub_xyz(other->f10, moby->f10));
                        if (other->fBC == 0x24C8) {
                            func_00474E58(other, moby, 0x800, 999.0f, point, push);
                            bounce = 0.25f;
                        } else if (func_00478000(other)) {
                            if (speed >= hoverbike_tuning.ram_speed_min * 0.5f) {
                                func_00474E58(other, moby, 0x800, damage, point, push);
                                bounce = 0.25f;
                            }
                        } else if (func_L01_00595A80(other)) {
                            Health *health = func_00476F70(other);
                            f32 amount;

                            if (health) {
                                health->f24 = 0;
                                health->f2A = 0;
                                health->f18 = 0;
                                amount = health->f4 + 1.0f;
                            } else {
                                amount = 9999.9f;
                            }
                            func_L00_005EAF80(other, moby, 0x800, D_0023EFE0, amount);
                        } else if (speed >= hoverbike_tuning.ram_speed_min) {
                            if (other && other->f24 && other->f24->f46 == 0x16) {
                                func_00474E58(other, moby, 0x800, damage, point, push);
                                bounce = spring(other, damage, bounce);
                            } else if (!func_00511D80(other) && other->f24 && other->f24->f46 == 5 && (other->f24->f45 & 0x40)) {
                                func_00474E58(other, moby, flags, damage, point, push);
                                bounce = spring(other, damage, bounce);
                            }
                        }
                    }
                }
                touched = 1;
                if (!func_L02_004C7538(kind)) {
                    moby->f10 = vu0_add_xyz(moby->f10, vu0_sub_xyz(D_0023EFF0, point));
                }
                normal = unit_of(vu0_sub_xyz(D_0023EFE0, point));
                if (vec_z(normal) > -0.6f) {
                    bounce = smaller(bounce, hoverbike_wall_bounce_max);
                }
                whole = 1;
                slide = part_along(normal, vars->velocity, bounce, &along, whole);
                if ((u8)leans(normal, bounce)) {
                    slide = vu0_scale_z(slide, vu0_float_x(1.01f / bounce));
                }
                low = 0.20000002f;
                high = 0.3f;
                if (soft || vec_z(normal) > -0.6f) {
                    f32 z = vec_z(slide);

                    slide = vu0_resize_xy(&slide, length_flat(slide) * 1.5f);
                    slide = vu0_set_z(slide, vu0_float_x(z));
                    low *= 0.5f;
                    high *= 0.5f;
                }
                rise = vu0_lane_z(vars->velocity);
                rise -= vec_z(slide);
                if (rise > low) {
                    high -= low;
                    low = rise - low;
                    high = low / high;
                    high = smaller(high, 1.0f);
                    low *= func_00475FB0(0.0f, 0.15144481f, high);
                    slide = vu0_add_z(slide, vu0_float_x(low));
                }
                vars->velocity = vu0_sub_xyz(vars->velocity, slide);
                if (along > 0.120000005f) {
                    if (!soft && !func_L02_004C7578(kind)) {
                        s32 count = lerp_int(10, 20, clamped(ratio(along - 0.120000005f, 0.18f), 0.0f, 1.0f));
                        vu0_q flight = vu0_scale_apart_xyz(vars->velocity, vu0_const_x(0x3F000000));
                        s32 n;

                        flight = vu0_sub_xyz(flight, vu0_scale_xyz(slide, vu0_const_x(0x3C23D70A)));
                        flight = vu0_sub_xyz(flight, vu0_scale_xyz(normal, vu0_const_x(0x3CF5C290)));
                        flight = vu0_add_z(flight, vu0_const_x(0x3DB851EC));
                        for (n = 0; n < count; n++) {
                            vu0_q place, way, pull;
                            f32 least = -0.060000002f;
                            f32 most = 0.060000002f;
                            vu0_q spread = random_vector(least, most);

                            if (dot(spread, normal) > 0.0f) {
                                spread = vu0_neg_xyz(spread);
                            }
                            way = vu0_add_xyz(flight, spread);
                            func_00473078(&place, 0.0f, 0.3f);
                            pull = normal;
                            pull = vu0_scale_xyz(pull, vu0_float_x(dot(place, normal)));
                            pull = vu0_scale_lit(pull, 0.8f);
                            place = vu0_sub_xyz(place, pull);
                            place = vu0_add_xyz(place, D_0023EFE0);
                            particle_spawn_tailed_streak(&place, &way, 0.0072000003f, func_00472E70(25, 50), 0x80003CFF, 0.0f, 2.0f, 0.98800004f);
                        }
                        func_004E2EF0(0, 0, moby);
                    }
                }
                if (moby->f20 == 3 || moby->f20 == 5) {
                    part = vars->velocity;
                    part = vu0_scale_lit(part, 0.052982014f);
                    if (vec_z(part) < 0.0f) {
                        part = vu0_set_z(part, vu0_const_x(0));
                    }
                    vars->velocity = vu0_sub_xyz(vars->velocity, part);
                }
            }
        }
        if (!hit) {
            break;
        }
    }
    moby->f98 = moby->f24->f10;
    return touched;
}
