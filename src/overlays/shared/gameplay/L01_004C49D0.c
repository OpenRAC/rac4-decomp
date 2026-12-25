/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-rerun-loop-opt -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

/* The state of the falling object. */
typedef struct {
    u8 pad0[0x58];
    u8 damage;
    u8 pad59[0xE0 - 0x59];
    s32 timer;
    f32 fE4;
    f32 fE8;
    s32 fEC;
    s32 dormant;
    s16 respawn_delay;
    s16 respawn_timer;
    u8 drops_from_air;
    u8 padF9[7];
    vu0_q f100;
} Vars;

/* The class of an object. */
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    u16 f44;
} Class;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[0x31 - 0x2D];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    u8 f68;
    u8 pad69[0x98 - 0x69];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *fAC;
    u8 padB0[0xB8 - 0xB0];
    Moby *fB8;
    s16 fBC;
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    f32 fF0;
    f32 fF4;
    f32 fF8;
};

/* An entry of the table of hits. */
typedef struct {
    u8 pad0[0x20];
    Moby *f20;
    u8 pad24[0x3C - 0x24];
    Moby *f3C;
} Hit;

/* What is registered for a class of object. */
typedef struct {
    s32 f0[2];
    f32 f8;
    void (*fC)(Moby *);
} Hook;

/* An object of the network's table; a player's health stands at f2F24. */
typedef struct {
    u32 f0;
    u8 pad4[0x2F24 - 4];
    f32 f2F24;
} Guber;

/* The camera, with its two shakes. */
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} View;

/* The damage that the blast hands out. */
typedef struct {
    vu0_q f0;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} Damage;

extern s32 current_level;
extern s32 current_mission;
extern u32 D_00220620;
extern u32 D_00220628;
extern s32 D_00222A98;
extern vu0_q camera_position;
extern View cameras;
extern Hit hit_records[];
extern Moby *sphere_hit_mobys[];
extern u8 *D_00298958[];
extern u8 *D_002989B4[];

extern s32 func_004420A0(vu0_q *, s32, void *, f32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick(s32 *);
extern s32 timer_tick_short(s16 *);
extern f32 angle_add(f32, f32);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern u8 *func_00492EC8(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern void func_004E1A58(Moby *, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Guber *func_005112C8(Moby *);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern void func_L00_005C0860(Moby *);
extern s32 big_blast_spawn(Moby *, vu0_q, vu0_q, s32, s32, f32);
extern void func_L01_004C5AD0(Moby *);
extern void func_L01_004C5EF0(Moby *);
extern void func_L01_004C6030(Moby *, s32);
extern void moby_pool_release(Moby *);

/* The last of the fB8 parent links from o, following at most eight of them. */
#define TOP(o) \
    ((o)->fB8 != NULL \
     ? ((o)->fB8->fB8 != NULL \
        ? ((o)->fB8->fB8->fB8 != NULL \
           ? ((o)->fB8->fB8->fB8->fB8 != NULL \
              ? ((o)->fB8->fB8->fB8->fB8->fB8 != NULL \
                 ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8 != NULL \
                    ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8 != NULL \
                       ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8->fB8 != NULL ? (o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8->fB8 : (o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8) \
                       : (o)->fB8->fB8->fB8->fB8->fB8->fB8) \
                    : (o)->fB8->fB8->fB8->fB8->fB8) \
                 : (o)->fB8->fB8->fB8->fB8) \
              : (o)->fB8->fB8->fB8) \
           : (o)->fB8->fB8) \
        : (o)->fB8) \
     : (o))

/* Sets the first flag; says whether it was clear before. */
static __inline__ s32 claim_first(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

/* The hit that an object took, 0 for none. */
static __inline__ Hit *hit_of(Moby *moby) {
    if (moby->f2C == 0xFF || (&hit_records[0] + moby->f2C)->f3C != moby) {
        return NULL;
    }
    return moby_damage_get(moby, 0x800, 0);
}

/* The player that an object belongs to, 0 for none. */
static __inline__ Guber *player_of(Moby *moby) {
    Guber *object = func_005112C8(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->f0 & D_00220628) >> D_00220620) == 0 ? object : 0;
    }
    return player;
}

/* The height of the ground under a place. */
static __inline__ f32 ground_under(vu0_q place) {
    return collision_ground_height(place, 0, 0, 0.5f, 32.0f);
}

/* Whether a place is not above a height. */
static __inline__ s32 is_below(vu0_q place, f32 height) {
    s32 below = vec_z(place) <= height;

    return (u8)below;
}

/* Sets one lane of a vector. */
static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void set_z(vu0_q *place, f32 height) {
    *place = vu0_set_z(*place, vu0_float_x(height));
}

/* A number in memory. */
static __inline__ f32 number_at(const f32 *at) {
    return *at;
}

/* The dot product of a vector with itself. */
static __inline__ f32 square_of(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_late_ones(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

/* The square of the distance between two places. */
static __inline__ f32 distance_square(vu0_q a, vu0_q b) {
    return square_of(vu0_sub_xyz(a, b));
}

/* Whether two places are closer than a distance. */
static __inline__ s32 is_within(vu0_q a, vu0_q b, f32 distance) {
    s32 within = distance_square(a, b) < distance * distance;

    return (u8)within;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize_sum(&r, vu0_sum_late_ones(vu0_mul(r, r)));
    return r;
}

/* The direction from one place to another. */
static __inline__ vu0_q direction(const vu0_q *from, Moby *const *to, vu0_q up) {
    vu0_q kept[1];
    vu0_q way;

    kept[0] = up;
    way = vu0_sub_xyz((*to)->f10, *from);
    vu0_normalize_sum(&way, vu0_sum_late_ones(vu0_mul(way, way)));
    return way;
}

/* The push on something at a place: mostly straight up, and a little along the way from the blast, made level. */
static __inline__ vu0_q push_from(const vu0_q *from, Moby *const *to) {
    vu0_q up = vu0_rotated_axis();
    vu0_q way = direction(from, to, up);
    vu0_q side = unit_of(vu0_cross_xyz(up, way, up));

    way = unit_of(vu0_cross_xyz(side, up, side));
    return vu0_add_xyz(vu0_scale_lit(way, 0.25f), vu0_scale_lit(up, 1.5f));
}

/* A number divided by another. */
#define PART_OF(all, parts) ({ f32 parts_ = (parts); (all) / parts_; })

/* Hurts everything near the blast: players by a tenth of their health, others by the blast's own damage. */
static __inline__ void hurt_around(Moby *moby, Vars *vars) {
    Damage damage;
    s32 count;
    s32 i;

    damage.f10 = moby;
    damage.f14 = 0x480801;
    damage.f18 = 2;
    damage.f20 = 0x480801;
    damage.f19 = 2;
    damage.f1A = moby->fBC;
    damage.f28 = -1;
    count = coll_test_sphere(&moby->f10, 8.0f, 0x1000, moby, 0);
    for (i = 0; i < count; i++) {
        Damage *hit;

        damage.f0 = push_from(&moby->f10, &sphere_hit_mobys[i]);
        damage.f0 = vu0_set_w(damage.f0, vu0_w_bits(0x45AFDF66));
        hit = &damage;
        if (player_of(sphere_hit_mobys[i])) {
            Guber *player = player_of(sphere_hit_mobys[i]);

            if (distance_square(moby->f10, sphere_hit_mobys[i]->f10) < 7.5625f) {
                damage.f1C = PART_OF(player->f2F24, 10.0f);
                moby_damage_queue(sphere_hit_mobys[i], hit);
            }
        } else if (class_vtable_get(sphere_hit_mobys[i]->fBC, 6, 0xD0)) {
            f32 reach = class_vtable_get(sphere_hit_mobys[i]->fBC, 6, 0xD0)->f8 + 3.0f;

            if (is_within(moby->f10, sphere_hit_mobys[i]->f10, reach)) {
                damage.f1C = vars->damage;
                moby_damage_queue(sphere_hit_mobys[i], hit);
            }
        } else {
            damage.f1C = vars->damage;
            moby_damage_queue(sphere_hit_mobys[i], hit);
        }
    }
}

/* Draws an object again with the look of its class. */
static __inline__ void show(Moby *moby) {
    moby->f34 &= ~0x41;
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
}

/* Hides an object. */
static __inline__ void hide(Moby *moby) {
    moby->f98 = 0;
    moby->f34 |= 0x41;
    moby->f34 &= ~0x1000;
}

/* A vector of its two halves. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Runs an object that falls and bursts: it waits for a hit or rises out of the ground, falls with a trail of smoke, hurts what
 * is near when it lands, and comes back after a while in a shower of sparks. drift is read before it is set, as on the
 * disc: only its w is left. The do while (0) around the store of the new flight keeps the load of its speed behind it. */
void func_L01_004C49D0(Moby *moby) {
    Vars *vars = moby->fAC;

    switch (moby->f20) {
    case 0:
        func_L01_004C5EF0(moby);
        if (vars->dormant) {
            moby_pool_release(moby);
        } else {
            func_L01_004C6030(moby, 1);
        }
        break;
    case 1: {
        Hit *hit = hit_of(moby);

        if (hit != NULL) {
            if (TOP(hit->f20)->fBC == 0x23F7) {
                Hook *hook = class_vtable_get(0x2682, 0, 0x28);

                if (hook != NULL && hook->fC != NULL) {
                    hook->fC(moby);
                }
            }
            func_L01_004C6030(moby, 2);
        }
        break;
    }
    case 5:
        if (claim_first(&moby->fBE)) {
            vars->timer = 120;
            moby->f31 = 0;
            moby->f34 |= 1;
            vars->fE8 = -1.0f;
        }
        moby->fF8 = angle_add(moby->fF8, 0.08726647f);
        if (vars->fE8 <= 0.0f) {
            vars->fE8 = ground_under(moby->f10);
        }
        if (timer_tick(&vars->timer)) {
            func_L01_004C6030(moby, 4);
        }
        callback_list_append(&D_00222A98, func_L01_004C5AD0, moby);
        break;
    case 4:
        if (claim_first(&moby->fBE)) {
            moby->f31 = 1;
            moby->f34 &= ~1;
            vars->fE4 = 0.38333336f;
        }
        moby->fF8 = angle_add(moby->fF8, 0.08726647f);
        if (vars->fE8 <= 0.0f) {
            vars->fE8 = ground_under(moby->f10);
        }
        vars->fE4 += 0.0055555557f;
        vars->fE4 = vars->fE4 > 0.6666667f ? 0.6666667f : vars->fE4;
        moby->f10 = vu0_sub_z(moby->f10, vu0_float_x(vars->fE4));
        if (is_below(moby->f10, vars->fE8)) {
            set_z(&moby->f10, vars->fE8);
            if (!vars->drops_from_air) {
                func_L01_004C6030(moby, 2);
            } else {
                func_L01_004C6030(moby, 1);
            }
            break;
        }
        callback_list_append(&D_00222A98, func_L01_004C5AD0, moby);
        break;
    case 2:
        if (claim_first(&moby->fBE)) {
            vars->timer = moby->f68 != 4 ? rand_int(0, 10) : 0;
        }
        if (timer_tick(&vars->timer)) {
            vu0_q tint;

            big_blast_spawn(moby, moby->f10, vu0_sub_xyz(camera_position, moby->f10), 1, 0, 5.0f);
            sound_play_moby(0, 0, moby);
            if (moby->f68 != 4) {
                cameras.f40 = 0.1f;
                cameras.f48 = 90;
                cameras.f20 = 0.2f;
                cameras.f28 = 60;
                cameras.f2C = 0;
            }
            hurt_around(moby, vars);
            tint = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3D4CCCCE, 0x3F800000));
            if (!((current_level == 1 || current_level == 21) && (current_mission == 25 || current_mission == 16))) {
                func_0047B320(moby, 0xEF, tint, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
            }
            if (vars->respawn_delay == -1) {
                func_L00_005C0860(moby);
            } else {
                func_L01_004C6030(moby, 6);
            }
        }
        break;
    case 3:
        if (claim_first(&moby->fBE)) {
            vars->timer = rand_int(10, 20);
            vars->fE8 = vu0_quad_z(moby->f10) + 20.0f;
        }
        if (timer_tick(&vars->timer)) {
            func_L01_004C6030(moby, 2);
        } else {
            f32 z = vu0_lane_z(moby->f10);
            f32 speed;
            f32 low, high;
            vu0_q place;
            vu0_q drift;
            vu0_q flight;
            u8 *smoke;

            math_approach_accel(&z, &vars->fE4, number_at(&vars->fE8), 0.027777778f, 0.027777778f, 0.33333334f);
            moby->f10 = vu0_set_z(moby->f10, vu0_load_x(z));
            moby->fF0 = angle_add(moby->fF0, rand_int(-10, 10) * 0.017453292f);
            moby->fF4 = angle_add(moby->fF4, rand_int(-10, 10) * 0.017453292f);
            moby->fF8 = angle_add(moby->fF8, rand_int(-5, 25) * 0.017453292f);
            flight = vu0_resize_copy(vars->f100, vars->fE4);
            do {
                vars->f100 = flight;
            } while (0);
            low = -1.0f;
            high = 1.0f;
            speed = vars->fE4;
            set_x(&drift, rand_range(low, high));
            set_y(&drift, rand_range(low, high));
            set_z(&drift, rand_range(low, high));
            drift = vu0_resize_copy(drift, rand_range(0.1f, 0.2f) * 0.016666668f);
            place = vu0_resize_copy(vars->f100, -rand_range(0.0016666668f, 0.016666668f));
            drift = vu0_add_xyz(drift, place);
            place = vu0_resize_copy(vars->f100, rand_range(0.0f, 1.0f) * speed);
            place = vu0_add_xyz(place, moby->f10);
            smoke = func_00492EC8(&place, &drift, 20, 60, 0x606060, 3, 80000.0f, 40000.0f, 1.0f, -0.0002f, 0.0f);
            if (smoke != NULL) {
                smoke[2] = *D_002989B4[0];
                smoke[3] = 0x44;
                if (rand_int(0, 1)) {
                    u8 *more;

                    smoke[3] = 0x48;
                    *(s32 *)(smoke + 4) = 0x70707F;
                    more = smoke + 0x20;
                    more[0x11] = 0x70;
                    more[0x12] = 0x70;
                    more[0x13] = 0x70;
                    *(s16 *)(more + 0x1E) = 0x7F;
                }
            }
            func_00492EC8(&moby->f10, &drift, 7, 127, 0xB0B0B0, 3, 80000.0f, 40000.0f, 1.0f, -0.0004f, 0.0f);
        }
        break;
    case 6:
        if (claim_first(&moby->fBE)) {
            hide(moby);
            func_004E1A58(moby, 1);
            vars->respawn_timer = vars->respawn_delay;
        }
        if (timer_tick_short(&vars->respawn_timer)) {
            vu0_q place;
            vu0_q velocity;

            place = moby->f10;
            place = vu0_add_z(place, vu0_const_x(0x3FC00000));
            if (!func_004420A0(&place, 1, moby, 1.0f)) {
                s32 i;

                if (vars->drops_from_air) {
                    f32 ground = ground_under(moby->f10);

                    if (0.0f < ground && __builtin_fabsf(vu0_lane_z(moby->f10) - ground) < 50.0f) {
                        set_z(&moby->f10, ground + rand_range(0.8f, 1.2f) * 20.0f);
                    }
                }
                for (i = 0; i < 8; i++) {
                    vu0_q spot;
                    u8 *spark;
                    f32 x, y, z;
                    f32 speed_x;

                    x = rand_range(-1.0f, 1.0f);
                    y = rand_range(-1.0f, 1.0f);
                    z = rand_range(0.0f, 1.0f);
                    spot = vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z));
                    spot = vu0_add_xyz(spot, moby->f10);
                    speed_x = rand_range(-2.0f, 2.0f) * 0.016666668f;
                    velocity = join(vu0_quad_xy(speed_x, rand_range(-2.0f, 2.0f) * 0.016666668f), vu0_z_const(0));
                    spark = func_00494FC8(&spot, &velocity, rand_int(25, 35), 10, 0xFF804020, 0x30804020, 840000.0f, 42000.0f, 0.0f, 1);
                    if (spark != NULL) {
                        spark[2] = D_00298958[97][14];
                    }
                }
                show(moby);
                if (!vars->drops_from_air) {
                    func_L01_004C6030(moby, 1);
                } else {
                    func_L01_004C6030(moby, 4);
                }
            }
        }
        break;
    }
    moby->f2C = 0xFF;
}
