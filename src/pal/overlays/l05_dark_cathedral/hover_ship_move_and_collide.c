/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
/* PAL counterpart of func_L05_004658B8. */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* The vector helpers stand in front of the types: gcse hashes the line of an asm, and the order of the stack slots follows the hash. */

/* vu0_cross_xyz with ACC in GCC's register for the accumulator ("a") instead of LO. The 50 Hz times of this version divide by 6,
 * which writes LO; the disc's order of the instructions shows that ACC does not depend on that. */
static __inline__ vu0_q cross_xyz(vu0_q old, vu0_q a, vu0_q b) {
    vu0_q r;
    s32 acc;

    __asm__("vopmula.xyz ACC, %1, %2" : "=a"(acc) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %2, %3" : "=j"(r) : "a"(acc), "j"(b), "j"(a), "0"(old));
    return r;
}

/* A vector made one long. */
static __inline__ vu0_q unit_at(const vu0_q *v) {
    vu0_q unit = *v;

    vu0_normalize(&unit);
    return unit;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector without its height. */
static __inline__ vu0_q level(vu0_q v) {
    return vu0_set_z(v, vu0_const_x(0));
}

/* Keeps one lane of a vector on one side of a limit. */
static __inline__ void keep_max_x(vu0_q *v, f32 limit) {
    *v = vu0_max_x(*v, vu0_lit_x(limit));
}
static __inline__ void keep_min_x(vu0_q *v, f32 limit) {
    *v = vu0_min_x(*v, vu0_lit_x(limit));
}
static __inline__ void keep_max_y(vu0_q *v, f32 limit) {
    *v = vu0_max_y(*v, vu0_lit_x(limit));
}
static __inline__ void keep_min_y(vu0_q *v, f32 limit) {
    *v = vu0_min_y(*v, vu0_lit_x(limit));
}
static __inline__ void keep_max_z(vu0_q *v, f32 limit) {
    *v = vu0_max_z(*v, vu0_lit_x(limit));
}
static __inline__ void keep_min_z(vu0_q *v, f32 limit) {
    *v = vu0_min_z(*v, vu0_lit_x(limit));
}

/* Half of a matrix's third row. */
static __inline__ vu0_q half_up(const vu0_q *rows) {
    return vu0_scale_apart_xyz(rows[2], vu0_const_x(0x3F000000));
}

typedef struct {
    u8 p0[0x10];
    u8 *collision;
} Class;

typedef struct {
    u8 p0[0x10];
    vu0_q position;
    u8 p20[4];
    Class *class_;
    u8 p28[0x98 - 0x28];
    u8 *collision;
    u8 p9C[0xAC - 0x9C];
    struct HoverShipVars *vars;
    u8 pB0[0xBC - 0xB0];
    s16 class_id;
    u8 pBE[2];
    vu0_q axes[3];
    u8 pF0[0x10];
} Moby;

typedef struct {
    u8 p0[0x2B8];
    s32 f2B8;
    s32 f2BC;
} Driver;

typedef struct HoverShipVars {
    u8 p0[0x170];
    Driver *vehicle;
    u8 p174[8];
    f32 height;
    u8 p180[8];
    s32 part_indices[18];
    s32 f1D0;
    u8 p1D4[0x22C - 0x1D4];
    f32 f22C;
    u8 p230[0x2A0 - 0x230];
    vu0_q velocity;
} HoverShipVars;

typedef struct {
    u8 p0[0x18];
    Moby *moby;
    u8 p1C[0x30 - 0x1C];
    vu0_q f30;
    vu0_q normal;
} CollisionHit;

typedef struct {
    u8 p0[9];
    u8 f9;
} MatchRules;

typedef struct {
    MatchRules *f0;
} MatchRulesPointer;

typedef struct {
    u8 *base;
} MobyArrayBase;

extern MatchRulesPointer match_rules;
extern MobyArrayBase D_00222B14;
extern CollisionHit collision_hit;
extern vu0_q coll_hit_pushed_position;
extern s32 coll_sphere_push(vu0_q *, s32, void *, f32);
extern s32 coll_sphere_collision_pieces(vu0_q *, s32, f32);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, s32, void *, f32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void hover_ship_push_off_bounds(Moby *, HoverShipVars *);

/* Whether what was hit ends the fall: the level itself or one of two kinds of moby. */
static __inline__ s64 is_stopped(HoverShipVars *vars) {
    s64 stopped = 0;

    if (vec_z(vars->velocity) < 0.0f) {
        if (collision_hit.moby == 0 || collision_hit.moby->class_id == 0x10C6 || collision_hit.moby->class_id == 0x1A47) {
            stopped = 1;
        }
    }
    return stopped;
}

/* A moby by its index. */
static __inline__ Moby *moby_at(s32 index) {
    return (Moby *)(D_00222B14.base + (index << 8));
}

/* Whether a surface is flat enough to land on while the vehicle falls. */
static __inline__ s32 is_floor(vu0_q normal, HoverShipVars *vars) {
    s32 floor = 0;

    if (vec_z(normal) > 0.8f && vu0_lane_z(vars->velocity) < 0.0f) {
        floor = 1;
    }
    return floor;
}

/* Moves a vehicle by its speed: slides it along what it hits, takes off the part of the speed that runs into it, pushes
 * it out of walls and keeps it inside the level. Returns 1 if it came down on something it bounces from. */
s32 hover_ship_move_and_collide(Moby *moby) {
    HoverShipVars *vars = moby->vars;
    s32 landed;
    vu0_q next, last, normal, delta, lifted, speed;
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
    if (match_rules.f0 != 0 && match_rules.f0->f9 == 0) {
        all = 0;
    }
    slots = vars->part_indices;
    {
        for (i = 0; i < 18; i++) {
            if (slots[i] != -1) {
                Moby *part = moby_at(slots[i]);

                if (all || part->class_id != 0x10C6) {
                    part->collision = part->class_->collision;
                }
            }
        }
    }
    if (vars->f1D0 != -1) {
        hover_ship_push_off_bounds(moby, vars);
    }
    lifted = moby->position;
    lifted = vu0_add_xyz(lifted, half_up(moby->axes));
    speed = vars->velocity;
    next = vu0_add_xyz(lifted, speed);
    moby->position = lifted;
    delta = vu0_sub_xyz(next, lifted);
    floor = 0;
again:
    fraction = collision_sweep_sphere(moby->position, next, 0x10004, moby, 2.5f);
    if (0.0f <= fraction && fraction < 1.0f) {
    hit:
        normal = unit_at(&collision_hit.normal);
        moby->position = vu0_add_xyz(moby->position, vu0_scale_apart_xyz(normal, vu0_const_x(0x3C03126F)));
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
            sound_play_moby_pal(6, 0, moby);
            sounded = 1;
        }
        speed = vars->velocity;
        speed = vu0_add_xyz(speed, vu0_scale_apart_xyz(normal, vu0_float_x(impact)));
        vars->velocity = speed;
        delta = vu0_scale_apart_xyz(delta, vu0_float_x(fraction));
        moby->position = vu0_add_xyz(moby->position, delta);
        if (vars->vehicle != 0 && collision_hit.moby != 0 && vars->vehicle->f2B8 == 0 && vars->vehicle->f2BC == 0
            && (collision_hit.moby->class_id == 0x10C6 || collision_hit.moby->class_id == 0x1A47)) {
            vu0_q side = cross_xyz(collision_hit.normal, moby->axes[0], collision_hit.normal);

            if (vec_z(side) > 0.0f) {
                side = vu0_scale_apart_xyz(side, vu0_const_x(0xBD20902E));
            } else {
                side = vu0_scale_apart_xyz(side, vu0_const_x(0x3D20902E));
            }
            vars->velocity = vu0_add_xyz(vars->velocity, side);
            vars->velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x3C40AD05));
        }
        if (is_stopped(vars) & 0xFF) {
            vars->velocity = level(vars->velocity);
        }
        if (collision_hit.moby != 0 && collision_hit.moby->class_id == 0x1981) {
            if (vec_z(vars->velocity) <= 0.0f) {
                if (vars->vehicle->f2B8 != 0) {
                    vars->velocity = level(vars->velocity);
                } else {
                    qzero_r(&vars->velocity);
                }
            }
            landed = 1;
            vars->f22C = vu0_lane_z(moby->position) - 2.5f;
        }
        if (floor && vec_z(vars->velocity) < 0.0f) {
            vars->velocity = level(vars->velocity);
        }
        if (flag == 0) {
            delta = vu0_scale_apart_xyz(vars->velocity, vu0_float_x(1.0f - fraction));
            fraction = collision_sweep_sphere(moby->position, vu0_add_xyz(moby->position, delta), 0x10004, moby, 2.5f);
            if (fraction < 1.0f) {
                if (0.0f <= fraction) {
                    flag = 1;
                    goto hit;
                }
            } else {
                moby->position = vu0_add_xyz(moby->position, delta);
            }
        }
    } else {
        moby->position = vu0_add_xyz(moby->position, delta);
    }
    for (tries = 0; tries < 4; tries++) {
        s32 moved = 0;

        if (coll_sphere_push(&moby->position, 4, moby, 2.5f)) {
            moby->position = coll_hit_pushed_position;
            moved = 1;
        }
        if (coll_sphere_collision_pieces(&moby->position, 0, 2.5f)) {
            moby->position = coll_hit_pushed_position;
            moved = 1;
        }
        if (moved == 0) {
            break;
        }
    }
    moby->position = vu0_sub_xyz(moby->position, half_up(moby->axes));
    keep_max_x(&moby->position, 10.0f);
    keep_min_x(&moby->position, 1013.0f);
    keep_max_y(&moby->position, 10.0f);
    keep_min_y(&moby->position, 1013.0f);
    keep_max_z(&moby->position, 10.0f);
    keep_min_z(&moby->position, 1013.0f);
    {
        for (i = 0; i < 18; i++) {
            if (slots[i] != -1) {
                Moby *part = moby_at(slots[i]);

                if (all || part->class_id != 0x10C6) {
                    part->collision = 0;
                }
            }
        }
    }
    if (vars->f1D0 != -1) {
        hover_ship_push_off_bounds(moby, vars);
    }
    vars->height = vu0_lane_z(moby->position);
    return landed;
}
