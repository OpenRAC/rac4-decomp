/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x74];
    f32 turned;
    s32 player;
    f32 turns;
    u8 pad80[4];
    u32 time;
    s32 stays;
    f32 top;
    s32 team;
    s32 last_team;
    f32 start;
    Moby *turner;
    f32 angle;
    u8 padA4[0xB0 - 0xA4];
    vu0_q stick;
    u8 padC0[4];
    f32 total;
    f32 speed;
    f32 fall;
    u8 padD0[8];
    s32 last_player;
    s32 camera;
    f32 fE0;
    f32 fE4;
    s32 end_camera;
    Moby *guard;
} BoltCrankVars;

typedef struct {
    u8 pad00[0x46];
    u8 f46;
} MobyClass;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *kind;
    u8 pad28[0x54 - 0x28];
    u8 anim;
    u8 pad55[0x67 - 0x55];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    BoltCrankVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF8 - 0xBF];
    f32 heading;
};

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x3C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*index)(Hero *);
} HeroTable;

struct Hero {
    u8 pad0000[0x14];
    HeroTable *vt;
    u8 pad0018[0xA0 - 0x18];
    vu0_q position;
    u8 pad00B0[8];
    f32 heading;
    u8 pad00BC[0x120 - 0xBC];
    f32 stick_x;
    f32 stick_y;
    u8 pad0128[8];
    u8 motion[0xA0];
    u8 pad01D0[0x370 - 0x1D0];
    s32 state_time;
    u8 pad0374[0x648 - 0x374];
    s32 anim_flags;
    s32 anim_busy;
    u8 pad0650[0x17A0 - 0x650];
    f32 target_heading;
    u8 pad17A4[0x22F0 - 0x17A4];
    s32 weapon_moby;
    u8 pad22F4[0x230A - 0x22F4];
    u8 busy;
    u8 pad230B[0x2318 - 0x230B];
    s32 weapon_id;
    u8 pad231C[0x25CC - 0x231C];
    s32 state;
    u8 pad25D0[0x2CE8 - 0x25D0];
    f32 camera_heading;
    u8 pad2CEC[0x2EF0 - 0x2CEC];
    Moby *body;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    s32 pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
    s32 team;
};

typedef struct {
    vu0_q position;
    vu0_q angle;
    u8 pad020[0x50 - 0x20];
    s32 active;
    u8 pad054[0x470 - 0x54];
} Camera;

typedef struct {
    vu0_q rows[4];
    vu0_q inverse[3];
    vu0_q angle;
} Cuboid;

typedef struct {
    u8 pad000[0x580];
    s16 points[0x2E];
    s16 cranks[1];
} Score;

extern s32 current_level;
typedef struct {
    s32 mode;
} Game;

extern Game multiplayer_match_mode;
extern s32 D_0021F218;
f32 bolt_crank_pull_speed = 0.0f;
extern Cuboid *level_cuboids_l01;
extern Camera cameras[];
extern Moby *D_L00_0026A8E0[];
extern Hero *hero_pointers_pal[];
extern Score match_state;

extern void camera_end_scripted_mode(s32, s32);
extern void mem_clear_quadword_pairs(void *, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_wrap_floor(f32);
extern f32 angle_distance(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 math_lerp_cosine(f32, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_approach_directed(f32 *, f32, f32, s32);
extern s32 func_00478000(Moby *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern Hero *local_hero_get_pal(s32);
extern void hero_set_anim(Hero *, s32, s32, s32, f32);
extern Hero *func_L00_00508A18(void);
extern s32 func_L00_005A1078(void);
extern Hero *player_get(s32);
extern s32 moby_is_null_or_class_1099_171c(Moby *);
extern void camera_scripted_set_position(s32, vu0_q);
extern void camera_scripted_set_angles(s32, vu0_q *);
extern void func_L01_00522CC0(s32, f32, f32);
extern void camera_scripted_start(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void moby_set_interact_record(Moby *, s32, s32, s32, s32);
extern s32 moby_disable_interaction(Moby *);
extern s32 moby_enable_interaction(Moby *);

static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a > b ? a : b;
}

static __inline__ f32 radians(f32 turns, f32 full) {
    return turns * full;
}

/* The square of the distance between two points on the ground. */
static __inline__ f32 distance2_xy(const vu0_q *a, const vu0_q *b) {
    vu0_q sum[1];
    vu0_q d = vu0_sub_xyz(*a, *b);

    sum[0] = vu0_sum_xy(vu0_mul(d, d));
    return vu0_read_x(sum[0]);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ f32 distance_xy(const vu0_q *a, const vu0_q *b) {
    return length_xy(vu0_sub_xyz(*a, *b));
}

static __inline__ f32 dot(const vu0_q *a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(*a, b), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* Every player may turn the crank. */
static __inline__ s32 may_turn(void) {
    return 1;
}

/* Whether this is the first time the crank's state is run. */
static __inline__ s32 first(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void set_z(Moby *moby, f32 z) {
    moby->position = vu0_set_z(moby->position, vu0_float_x(z));
}

/* Raises the crank and tells whether it has reached the height. */
static __inline__ s32 raised(Moby *moby, BoltCrankVars *vars) {
    moby->position = vu0_add_z(moby->position, vu0_const_x(0x3C23D70B));
    return vars->top <= vec_z(moby->position);
}

/* Lowers the crank and tells whether it has reached the height. */
static __inline__ s32 lowered(Moby *moby, BoltCrankVars *vars) {
    moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3C23D70B));
    return vec_z(moby->position) <= vars->top - 0.5f;
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Sine and cosine of the three angles. */
#define GET_PAIRS(angles, qx, qy, qz, vf15)    \
    qx = vu0_call_c60(angles[0], vf15);        \
    qy = vu0_call_c60(angles[1], vf15);        \
    qz = vu0_call_c60(angles[2], vf15)

/* The matrix of a heading: the angles (0, 0, heading) to three rows, and the unit vector as the fourth. A macro, so that its three
 * calls of the sine share their state variable with the call of unit_direction's angle, as one function's variable does. */
#define HEADING_BASIS(rows, value, vf15)                                                            \
{                                                                                                   \
    f32 heading = (value);                                                                          \
    f32 angles[4];                                                                                  \
                                                                                                    \
    angles[0] = 0.0f;                                                                               \
    angles[1] = 0.0f;                                                                               \
    angles[2] = heading;                                                                            \
    angles[3] = 0.0f;                                                                               \
    {                                                                                               \
        const f32 *angle = angles;                                                                  \
        f32 sc[2];                                                                                  \
        f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;                                                     \
        vu0_q qx, qy, qz;                                                                           \
                                                                                                    \
        vu0_store_unit(&(rows)[3]);                                                                 \
        GET_PAIRS(angle, qx, qy, qz, vf15);                                                         \
        sc[0] = vec_x(qx);                                                                          \
        sc[1] = vec_x(__builtin_prot3w(qx));                                                        \
        sx = sc[0];                                                                                 \
        cx = sc[1];                                                                                 \
        sc[0] = vec_x(qy);                                                                          \
        sc[1] = vec_x(__builtin_prot3w(qy));                                                        \
        sy = sc[0];                                                                                 \
        cy = sc[1];                                                                                 \
        sc[0] = vec_x(qz);                                                                          \
        sc[1] = vec_x(__builtin_prot3w(qz));                                                        \
        sz = sc[0];                                                                                 \
        cz = sc[1];                                                                                 \
        sxsy = sx * sy;                                                                             \
        cxsy = cx * sy;                                                                             \
        (rows)[0] = make_row(cy * cz, cy * sz, -sy);                                                \
        (rows)[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);                    \
        (rows)[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);                   \
    }                                                                                               \
}

static __inline__ vu0_q turned4(vu0_q v, const vu0_q *m) {
    vu0_q turned[1];

    turned[0] = vu0_turn4_hi(v, m);
    return turned[0];
}

/* A vector on the ground of a length at an angle; w comes from v. */
static __inline__ vu0_q direction(vu0_q v, f32 angle, f32 length) {
    f32 sc[2];
    s32 vf15;

    vu0_sin_cos(angle, sc, vf15);
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(sc[1] * length, sc[0] * length), vu0_pair_const_q(0, 0)));
}

/* The direction of a sine and cosine on the ground; w comes from v. */
static __inline__ vu0_q unit_direction(vu0_q v, vu0_q lanes, u64 zw) {
    f32 sc[2];

    vu0_lanes_xy(lanes, sc);
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(sc[1], sc[0]), zw));
}

static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[1];

    return vu0_resize_open_in(v, length, saved);
}

static __inline__ s32 is_below(Hero *hero, f32 z) {
    return vec_z(hero->position) < z;
}

/* The first player where there is none. */
static __inline__ vu0_q place_of(Hero *hero) {
    if (hero == 0) {
        hero = func_L00_00508A18();
    }
    return hero->position;
}

static __inline__ f32 angle_to(vu0_q from, vu0_q to) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The bolt crank: a player who presses the button next to it walks around it and turns it, and it sinks into the
 * ground at the end. The direction of the player is read before it is set, as on the disc: only its w is left. */
void bolt_crank_update(Moby *moby) {
    BoltCrankVars *vars = moby->vars;

    if (vars->guard != 0) {
        if (vars->guard->state == 0xFE) {
            vars->guard = 0;
        } else if (vars->guard->state == 0xFD) {
            vars->guard = 0;
        }
    }
    if (vars->player != -1) {
        Hero *hero = local_hero_get_pal(vars->player);
        if ((hero == 0 || hero->state != 0x37) && moby->state == 3) {
            if (1.0f <= vars->turned) {
                if (vars->stays != 0) {
                    func_00474368(moby, 1, -1);
                } else {
                    sound_play_moby_pal(0, 0, moby);
                    func_00474368(moby, 7, -1);
                }
                if (cameras[vars->player].active != 0 && multiplayer_match_mode.mode != 1) {
                    camera_end_scripted_mode(vars->player, 2);
                }
            } else {
                if (cameras[vars->player].active != 0 && multiplayer_match_mode.mode != 1) {
                    camera_end_scripted_mode(vars->player, 2);
                }
                vars->player = -1;
                func_00474368(moby, 1, -1);
            }
        }
    }
    if (vars->turner != 0) {
        if ((moby->state != 5 && moby->state != 6) || 6.25f < distance2_xy(&moby->position, &vars->turner->position)) {
            vars->turner = 0;
            func_00474368(moby, 1, -1);
        }
    }
    switch (moby->state) {
    case 0: {
        vu0_q place;

        moby->fBE &= ~4;
        set_z(moby, collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f) + -0.300000012f);
        place = moby->position;
        vars->top = vec_z(place);
        vars->stick = 0;
        vars->start = 1.0f;
        vars->team = 10;
        vars->last_team = 10;
        vars->player = -1;
        moby_set_interact_record(moby, 10, 0, 1, 0);
        func_00474368(moby, 1, -1);
        if (fabs_asm(vars->turned) == 1.0f) {
            set_z(moby, vars->top - 0.5f);
            func_00474368(moby, 8, -1);
            moby->fBE |= 4;
        } else {
            vars->turned = 0.0f;
        }
        break;
    }
    case 1: {
        Hero *hero;
        s32 i;

        if (vars->turned < 1.0f && vars->guard == 0 && (current_level != 1 || D_0021F218 != 0x25)) {
            moby_enable_interaction(moby);
        } else {
            moby_disable_interaction(moby);
        }
        hero = hero_pointers_pal[0];
        for (i = 0; i < 10; i++, hero = hero_pointers_pal[i]) {
            if (hero != 0) {
                s32 near = distance_xy(&moby->position, &hero->position) < 2.8f;
                s32 idle = hero->busy == 0;
                s32 allowed = may_turn();
                s32 facing = angle_distance(hero->heading, angle_to(place_of(hero), moby->position)) < 19.198622f;
                s32 level = fabs_asm(vu0_lane_z(hero->position) - 0.3f - vu0_lane_z(moby->position)) < 0.4f;
                s32 standing = hero->weapon_id == 1 && hero->weapon_moby != 0;
                s32 pressed = pad_pressed_within(0x80, 0xA, 0, hero->pad) != 0;
                s32 waited = vars->time >= 0x1A;

                if (near && idle && allowed && facing && level && standing && pressed && waited) {
                    s32 free = 1;
                    Moby *other;
                    s32 n;

                    if (multiplayer_match_mode.mode == 1) {
                        if (hero->team == 0 && vars->turned == 1.0f) {
                            free = 0;
                        } else if (hero->team == 1 && vars->turned == -1.0f) {
                            free = 0;
                        }
                    }
                    if (vars->guard != 0) {
                        free = 0;
                    }
                    if (func_L00_005A1078()) {
                        free = 0;
                    }
                    for (n = 0, other = D_L00_0026A8E0[0]; other != 0; n++, other = D_L00_0026A8E0[n]) {
                        if (!func_00478000(other) && (other == 0 || other->kind == 0 || other->kind->f46 != 0x16) &&
                            !moby_is_null_or_class_1099_171c(other) &&
                            !vu0_moved(moby->position, other->position, vu0_lit_x(3.2f))) {
                            free = 0;
                            break;
                        }
                    }
                    if (free) {
                        vars->fall = 0.0f;
                        vars->time = 0;
                        vars->total = vars->turned * radians(vars->turns, 6.2831855f);
                        vars->player = hero->index;
                        vars->last_player = hero->index;
                        bolt_crank_pull_speed = 0.0f;
                        hero->vt->set_state(hero, 0x37, 1, 0, 1);
                        if (multiplayer_match_mode.mode != 1) {
                            if (vars->camera >= 0) {
                                camera_scripted_start(i, cameras[i].position, &cameras[i].angle, 3, 0x96, 0);
                                camera_scripted_set_angles(i, &level_cuboids_l01[vars->camera].angle);
                                camera_scripted_set_position(i, level_cuboids_l01[vars->camera].rows[3]);
                                func_L01_00522CC0(i, vars->fE0, vars->fE4);
                            }
                            func_00474368(moby, 3, -1);
                        } else if (hero->team == 0) {
                            func_00474368(moby, 3, -1);
                        } else {
                            func_00474368(moby, 4, -1);
                        }
                        break;
                    }
                }
            }
        }
        if (moby->state == 1) {
            if (vars->turned < 1.0f || multiplayer_match_mode.mode == 1) {
                if (vars->time == 0) {
                    vars->start = vars->turned;
                }
                vars->time++;
                if (multiplayer_match_mode.mode != 1) {
                    f32 ticks = 100.0f; func_00476080(&vars->turned, 0.0f, vars->start / ticks);
                    if (0.0f < vars->turned) {
                        f32 full = vars->turns * 6.2831855f; moby->heading = angle_wrap_floor(math_lerp_cosine(0.0f, full * vars->start, vars->turned / vars->start));
                    }
                    if ((u8)raised(moby, vars)) {
                        set_z(moby, vars->top);
                    }
                }
            } else if (vars->stays != 0) {
                if ((u8)lowered(moby, vars)) {
                    set_z(moby, vars->top - 0.5f);
                }
            }
        }
        break;
    }
    case 3:
    case 4: {
        f32 before, around, z, change, speed, length, ground, wanted, out;
        vu0_q m[4];
        s32 vf15;
        vu0_q stick, push, way, step, gap, moved;
        Hero *hero;

        if (first(moby)) {
            moby_disable_interaction(moby);
        }
        hero = player_get(vars->player);
        if (hero == 0) {
            vars->player = -1;
            func_00474368(moby, 1, -1);
            break;
        }
        if ((fabs_asm(vars->turned) == 1.0f || pad_pressed_within(0x80, 0xA, 0, hero->pad) != 0) && hero->state_time >= 0x33) {
            hero->vt->set_state(hero, 0, 1, 0, 1);
            if (fabs_asm(vars->turned) == 1.0f && vars->stays == 0) {
                if (multiplayer_match_mode.mode == 1) {
                    if (vars->team != 10) {
                        match_state.points[vars->team] -= 10;
                        if (match_state.cranks[vars->team] > 0) {
                            match_state.cranks[vars->team]--;
                        }
                    }
                    vars->team = hero->team;
                    match_state.points[vars->team] += 10;
                    match_state.cranks[vars->team]++;
                    moby->f67 = 1;
                    sound_play_moby_pal(0, 0, moby);
                    func_00474368(moby, 1, -1);
                } else {
                    sound_play_moby_pal(0, 0, moby);
                    func_00474368(moby, 7, -1);
                }
            } else {
                func_00474368(moby, 1, -1);
            }
            if (multiplayer_match_mode.mode != 1) {
                s32 player = hero->vt->index(hero);

                if (vars->end_camera != -1) {
                    camera_end_scripted_mode(vars->player, 2);
                    camera_scripted_start(vars->player, cameras[player].position, &cameras[player].angle, 2, 0x96, 0);
                    camera_scripted_set_angles(vars->player, &level_cuboids_l01[vars->end_camera].angle);
                    camera_scripted_set_position(vars->player, level_cuboids_l01[vars->end_camera].rows[3]);
                } else {
                    camera_end_scripted_mode(player, 2);
                }
            }
            vars->player = -1;
            break;
        }
        before = angle_to(moby->position, place_of(hero));
        stick = vu0_join(vu0_quad_floats(-hero->stick_x, -hero->stick_y), vu0_pair_const_q(0, 0));
        push = vu0_copy(stick);
        length = length_xy(stick);
        if (1.0f < length) {
            stick = vu0_scale_xyz(push, vu0_float_x(1.0f / length));
        }
        HEADING_BASIS(m, hero->camera_heading, vf15);
        stick = turned4(stick, m);
        way = unit_direction(way, vu0_call_c60(hero->heading, vf15), vu0_pair_const(0, 0));
        change = dot(&vars->stick, stick) - vars->speed;
        change = smaller(0.0022f, change);
        change = larger(-0.0022f, change);
        vars->stick = stick;
        speed = vars->speed + change;
        speed = smaller(0.07400001f, speed);
        speed = larger(0.0f, speed);
        vars->speed = speed;
        if (fabs_asm(speed) < 0.00055f) {
            vars->speed = 0.0f;
        }
        moved = vu0_resize_copy(way, vars->speed);
        set_vec(&step, &moved);
        if ((hero->anim_flags & 2) && hero->body->anim == 0x1B) {
            hero_set_anim(hero, 0x1C, 0, 0, 6.0f);
        }
        if (hero->body->anim != 0x1B && hero->anim_busy == 0) {
            if (hero->body->anim == 0x1D && fabs_asm(vars->speed) == 0.0f) {
                hero_set_anim(hero, 0x1C, 0, 0, 12.0f);
            } else if (hero->body->anim == 0x1C && 0.0f < vars->speed) {
                hero_set_anim(hero, 0x1D, 0, 0, 12.0f);
            } else if (hero->body->anim == 0x1D && 0.044400007f < vars->speed) {
                hero_set_anim(hero, 0x1E, 0, 0, 12.0f);
            } else if (hero->body->anim == 0x1E && vars->speed < 0.029600004f) {
                hero_set_anim(hero, 0x1D, 0, 0, 13.0f);
            }
        }
        z = vec_z(hero->position);
        hero->position = vu0_add_xyz(hero->position, step);
        around = angle_to(moby->position, place_of(hero));
        step = direction(step, around, 1.05f);
        gap = vu0_sub_xyz(vu0_add_xyz(moby->position, step), hero->position);
        gap = vu0_set_z(gap, vu0_const_x(0));
        out = -length_xy(gap);
        game_spring(&out, &bolt_crank_pull_speed, 0.0f, 0.0216f, 0.43200004f, 0.14000002f);
        gap = resized(gap, bolt_crank_pull_speed);
        hero->position = vu0_add_xyz(hero->position, gap);
        hero->position = vu0_set_z(hero->position, vu0_float_x(z));
        hero->target_heading = angle_add_pal(1.5707964f, around);
        angle_approach_directed(&hero->heading, hero->target_heading, 0.12566371f, 0);
        vars->fall += 0.00392f;
        hero->position = vu0_sub_z(hero->position, vu0_float_x(vars->fall - 2.0f));
        ground = collision_ground_height(hero->position, 0, 0, 0.5f, 32.0f);
        hero->position = vu0_sub_z(hero->position, vu0_const_x(0x40000000));
        if ((u8)is_below(hero, ground)) {
            hero->position = vu0_set_z(hero->position, vu0_float_x(ground));
            vars->fall = 0.0f;
        }
        if (hero->body->anim != 0x1B) {
            wanted = angle_add_pal(0.2617994f, around);
            angle_approach_directed(&moby->heading, wanted, 0.06283186f, 0);
            if (1.0471976f < angle_sub_pal(moby->heading, wanted)) {
                moby->heading = angle_sub_pal(moby->heading, 1.0471976f);
            } else if (angle_sub_pal(moby->heading, wanted) < -1.0471976f) {
                moby->heading = angle_add_pal(moby->heading, 1.0471976f);
            }
        }
        if (moby->state == 3) {
            vars->total += angle_distance(around, before);
        } else {
            vars->total -= angle_distance(around, before);
        }
        vars->turned = larger(-1.0f, smaller(1.0f, vars->total / (vars->turns * 6.2831855f)));
        vars->last_team = hero->team;
        mem_clear_quadword_pairs(hero->motion, 0xA0);
        break;
    }
    case 5:
    case 6: {
        f32 angle, turn;

        if (first(moby)) {
            moby_disable_interaction(moby);
            vars->time = 0;
            vars->total = vars->turned * radians(vars->turns, 6.2831855f);
        }
        angle = angle_to(moby->position, vars->turner->position);
        turn = angle_distance(angle, vars->angle);
        vars->angle = angle;
        vars->total += turn;
        vars->turned = larger(-1.0f, smaller(1.0f, vars->total / (vars->turns * 6.2831855f)));
        moby->heading = angle_add_pal(moby->heading, turn);
        if (1.0f <= fabs_asm(vars->turned)) {
            vars->turner = 0;
            if (vars->stays != 0) {
                func_00474368(moby, 1, -1);
            } else {
                sound_play_moby_pal(0, 0, moby);
                func_00474368(moby, 7, -1);
            }
        }
        break;
    }
    case 7:
        if ((u8)lowered(moby, vars)) {
            if (vars->end_camera != -1 && multiplayer_match_mode.mode != 1) {
                camera_end_scripted_mode(vars->last_player, 2);
            }
            set_z(moby, vars->top - 0.5f);
            vars->turned = 1.0f;
            moby->fBE |= 4;
            func_00474368(moby, 8, -1);
        }
        break;
    case 8:
        if (first(moby)) {
            moby_disable_interaction(moby);
        }
        vars->turned = 1.0f;
        moby->fBE |= 4;
        break;
    case 9:
        if (first(moby)) {
            moby_disable_interaction(moby);
        }
        vars->turned = 0.0f;
        moby->fBE &= ~4;
        set_z(moby, vars->top - 0.5f);
        break;
    case 10:
        if (first(moby)) {
            sound_play_moby_pal(0, 0, moby);
        }
        if ((u8)raised(moby, vars)) {
            set_z(moby, vars->top);
            func_00474368(moby, 1, -1);
        }
        break;
    }
}
