/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Class;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;        /* direction before the wait */
    Obj *f30;         /* the object it sticks to */
    Obj *f34;
    u8 pad38[4];
    s16 f3C;
    u8 pad3E[2];
    f32 f40[3];       /* the last target position */
    u8 f4C;
    u8 pad4D[3];
    Obj *target;         /* target */
    u8 pad54[4];
    f32 f58;          /* speed */
    u8 pad5C[8];
    s16 f64;
    u8 f66;
    u8 f67;
    u8 pad68[4];
    s32 f6C;          /* trail slot */
    vu0_q forward;    /* direction */
    vu0_q f80;
    vu0_q f90;
    s32 path;
    s32 fA4;
    u8 *owner;          /* owner player */
    u8 padAC[8];
    s32 fB4;
    u64 fB8;
} HomingRocketPvars;

struct Obj {
    u8 pad0[0x10];
    vu0_q f10;        /* position */
    u8 f20;           /* state */
    u8 pad21[0x24 - 0x21];
    Class *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[2];
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    HomingRocketPvars *fAC;
    u8 padB0[0xB8 - 0xB0];
    Obj *fB8;
    s16 fBC;
    u8 padBE[0xC0 - 0xBE];
    vu0_q fC0[3];     /* matrix rows */
};

/* a byte of the vars block */
#define VAR_U8(v, off) (*(u8 *)((u8 *)(v) + (off)))

typedef struct {
    vu0_q q;
} Vec;

typedef struct {
    u8 rocket_id;
    u8 type;
    u8 team;
    u8 pad3;
} HomingRocketMessage;

typedef struct {
    vu0_q dir;        /* 0xB0 */
    Obj *moby;        /* 0xC0 */
    s32 flags;        /* 0xC4 */
    u8 b8;
    u8 b9;
    u16 cls;
    f32 damage;       /* 0xCC */
    s32 d0;
    s32 d4;
    s32 d8;
} Event;

typedef struct {
    u8 pad0[0x18];
    Obj *f18;
    s32 f1C;
    f32 f20[4];
    u8 pad30[0x10];
    f32 f40[4];
} Track;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 pad_C[4];
    u64 f10;
    u8 pad18[0x258 - 0x18];
    s32 f258;
    u8 pad25C[0x7F8 - 0x25C];
    u8 f7F8;
} Net;

typedef struct {
    vu0_q row[4];
} Trail;

typedef struct {
    u8 pad0[0x2FB0];
    f32 damage_multiplier;
} Player;

typedef struct {
    u8 pad0[0x2F];
    u8 f2F;
} Item;

typedef struct {
    f32 f0;
    u8 pad4[0x10];
    f32 f14;
} Info;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x54];
    Obj *f5C;
} Motion;

typedef struct {
    s32 f0;
    u8 pad4[0x26 - 4];
    s16 f26;
    f32 f28;
    u8 pad2C[0x38 - 0x2C];
} Entry;

extern u32 game_frame_count;
extern f32 damage_bonus_per_mod;
extern s32 multiplayer_match_mode;
extern s32 draw_callbacks;
extern s32 D_L00_00222390;
extern Trail rocket_trail_points[];
extern u8 *hero_pointers_pal[];
extern Track trace_result;
extern Net online_session_state_pal;
extern s32 homing_rocket_dme_message_type[];
extern void homing_rocket_draw_tail_effects(void);

extern void func_00474368(void *, s32, s32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern Info *moby_get_damage_vars_pal(void *);
extern s32 weapon_get_special_mod(s32, s32);
extern void homing_rocket_turn_toward(void *, vu0_q, vu0_q, f32, f32, f32);
extern void func_L01_0040FBE8(void *, vu0_q *, vu0_q *, f32);
extern void projectile_path_follow_ground(s32, vu0_q *, s32, s32);
extern void projectile_path_release(s32);
extern void homing_rocket_get_tail_position_level(void *, vu0_q *);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern void homing_rocket_lay_exhaust_trail(void *, vu0_q, s32);
extern void callback_list_append_pal(void *, void (*)(void), void *);
extern void homing_rocket_release_team_slot(void *);
extern void moby_delete_pal(void *);
extern s32 timer_tick_short(void *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern f32 weapon_get_distance_damage(void *, s32, f32, f32, f32);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern Item *func_0054A290__pal(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern Obj *coll_test_line(vu0_q *, vu0_q *, s32, Obj *, void *);
extern void moby_damage_queue(Obj *, Event *);
extern Motion *moby_get_motion_vars_pal(Obj *);
extern Entry *func_L00_00705200(s32);
extern void charge_attached_update(void *, void *, s16, s32, s32, s32, s32);
extern void moby_timed_attachment_update(void *, void *, s16, s32, s32);
extern void moby_damage_queue_hit_pal(Obj *, Obj *, f32, s32, vu0_q, vu0_q);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 player_update_effect_detail_rating(void *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void rocket_burst(void *, vu0_q *, void *, s32);

/* v with w set to 1. */
static __inline__ vu0_q set_one_w(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* The xyz dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q weight, sum;
    f32 x;
    weight = vu0_ones();
    sum = vu0_sum_slot_xyz(vu0_mul(a, b), weight, &saved[0]);
    x = vu0_read_x(sum);
    saved[0] = sum;
    return x;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(v, v), weight, &saved[0]);

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q gap = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(gap, gap), vu0_ones(), &saved[0]);

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* x and y of one vector, z and w of another. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Stores x, y and z as three floats. */
static __inline__ void store3(f32 *v, vu0_q q) {
    v[0] = vec_x(q);
    v[1] = vec_y(q);
    v[2] = vec_z(q);
}

/* Whether p lies outside the world. */
static __inline__ s32 isOutside(vu0_q p) {
    s32 r = 0;
    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f ||
        vec_z(p) < 2.0f || vec_z(p) > 1021.0f) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 isPod(Obj *m) {
    s32 r = 0;
    if (m != 0 && m->f20 != 0xFE && m->f20 != 0xFD && (m->fBC == 0x186D || m->fBC == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 inState(Obj *m, s32 state) {
    return m->f20 == state;
}

/* Tests the line from one point to another and wakes a pod that it hits. */
static __inline__ Obj *trace(s32 index, vu0_q *from, vu0_q *to, s32 mode, Obj *ignore, Event *ev) {
    Obj *hit;
    if (index >= 0 && hero_pointers_pal[index] != 0) {
        index = *(s32 *)(hero_pointers_pal[index] + 0x2F14);
    } else {
        index = -1;
    }
    player_mobys_restore_collision_except(index);
    hit = coll_test_line(from, to, mode, ignore, ev);
    if (hit != 0) {
        if (isPod(trace_result.f18) && inState(trace_result.f18, 3)) {
            func_00474368(trace_result.f18, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Whether a player has the item in slot 4 with its upgrade in use. */
static __inline__ s64 isGuided(u8 *player) {
    s64 r = 0;
    if (player != 0 && *(s32 *)(player + 0x26E4) != 0 && weapon_get_special_mod(*(s32 *)(player + 0x26E4), 4) == 1) {
        s32 set = *(s32 *)(player + 0x1AE0) != 0;
        r = set;
    }
    return r & 0xFF;
}

/* Whether a step brought a point less than half the step nearer. */
static __inline__ s32 isPast(f32 before, f32 after, f32 step) {
    s32 r = before - after < step * 0.5f;
    return (u8)r;
}

/* The length of v without its height. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Whether two points are further apart than range, height left out. */
static __inline__ s32 isFar(vu0_q a, vu0_q b, f32 range) {
    f32 apart = length_xy(vu0_sub_xyz(a, b));
    s32 r = range + 15.0f < apart;
    return (u8)r;
}

/* Updates the guided shot: steers it at its target, moves it, tests what it hits, sticks to it and explodes. */
void homing_rocket_update(Obj *arg0) {
    vu0_q pos;
    Vec off;
    vu0_q side;
    vu0_q trail;
    f32 floor;
    vu0_q start;
    vu0_q normal;
    vu0_q away;
    vu0_q surface;
    vu0_q facing;
    vu0_q away2;
    vu0_q surface2;
    vu0_q facing2;
    Obj *other;
    vu0_q up;
    s32 reached;
    s32 ground;
    vu0_q move;
    HomingRocketPvars *vars;
    vu0_q step;
    Obj *target;
    u8 *player;
    s32 homing;
    f32 turn;
    f32 offLen;
    f32 turnRate;
    f32 turnMax;
    f32 range;
    f32 len;
    s32 mode;
    s32 id;

    vars = arg0->fAC;
    other = 0;
    player = vars->owner;
    target = vars->target;
    if (arg0->f20 == 0) {
        vars->f4C = 0;
        func_00474368(arg0, 1, -1);
    }
    start = arg0->f10;
    homing = 1;
    up = gravity_get_direction(arg0->f10, 1);
    if (target != 0) {
        Info *info = moby_get_damage_vars_pal(target);
        if (VAR_U8(vars, 0xBC) != 2 && (target->f20 == 0xFE || (target->f20 == 0xFD || (info != 0 && info->f0 <= 0.0f)))) {
            vars->target = 0;
            target = 0;
        } else {
            pos = target->f10;
            if (info != 0) {
                pos = vu0_add_xyz(pos, vu0_scale_xyz(target->fC0[2], vu0_load_x(info->f14)));
            }
        }
    }
    reached = 0;
    ground = 0;
    if (vars->fB4 != -1) {
        if (!(vars->fB8 & 0xFF00FF0000000000ULL)) {
            if (VAR_U8(vars, 0xBC) != 2 && VAR_U8(vars, 0xBC) != 4) {
                homing = 0;
            }
        }
    }
    turn = 2.0f;
    turnRate = 0.0187199998f;
    turnMax = 40.0f;
    {
        vu0_q to = vu0_sub_xyz(*(vu0_q *)(vars->owner + 0x1A80), arg0->f10);
        f32 square = dot(to, to);
        if (target == 0 && square > 0.0f && *(s32 *)(vars->owner + 0x2318) == 4 && isGuided(player)) {
            f32 along = dot(vars->forward, to);
            f32 near = 40.0f;
            if (square < near) {
                turnMax += (near - square) / near * 35.0f;
            }
            homing_rocket_turn_toward(arg0, to, up, along, turnMax, 0.0187199998f);
        }
    }
    if (target != 0 && ((game_frame_count & 3) || (vars->fB8 & 0xFFFF00000000ULL) == 0x200000000ULL) && vars->f64 < 0x12A
        && *(s8 *)&target->f20 >= 0 && vars->f66) {
        vu0_q c;
        f32 dist;
        f32 *v = vars->f40;

        off.q = vu0_sub_xyz(pos, join(vu0_load_pair(v[0], v[1]), vu0_load_pair(v[2], 0)));
        c = vu0_add_xyz(vu0_add_xyz(pos, off.q), vars->f90);
        c = vu0_sub_xyz(c, arg0->f10);
        if (vars->fB4 != -1 && VAR_U8(vars, 0xBD) == 0) {
            switch (VAR_U8(vars, 0xBC)) {
            case 2:
                turn = -7.0f;
                turnRate = 18.8495559f;
                turnMax = 10800.0f;
                homing = 1;
                break;
            case 3:
                turn = 7.0f;
                break;
            case 4:
                homing = 1;
                turn = 7.0f;
                break;
            }
        }
        {
            {
            vu0_q saved[1];
            vu0_q root[2];
            vu0_q part, sum;
            s32 acc;

            part = vu0_sum_acc(vu0_mul(vars->forward, c), vu0_ones(), acc);
            saved[0] = part;
            dist = vu0_read_x(part);
            sum = vu0_sum_acc(vu0_mul(c, c), vu0_ones(), acc);
            range = vu0_read_x(vu0_sqrt(sum, root));
            }
        }
        len = length(vu0_sub_xyz(pos, arg0->f10));
        offLen = length(off.q);
        if (turn < dist && range != 0.0f && offLen != 0.0f) {
            homing_rocket_turn_toward(arg0, c, up, dist, turnMax, turnRate);
            if (len <= vars->f58 && homing
                && coll_test_line(&arg0->f10, &pos, 0x1002, *(Obj **)(vars->owner + 0x2EF0), 0) == 0) {
                *(vu0_q *)&trace_result.f20 = pos;
                trace_result.f1C = -1;
                trace_result.f18 = target;
                reached = 1;
            }
        } else if ((vars->fB8 & 0xFFFF00000000ULL) == 0x200000000ULL) {
            if (dist < 0.0f || len <= vars->f58) {
                *(vu0_q *)&trace_result.f20 = pos;
                trace_result.f1C = -1;
                trace_result.f18 = target;
                reached = 1;
            }
        } else if (VAR_U8(vars, 0xBC) == 0 && dist < 0.0f) {
            VAR_U8(vars, 0xBE) = 1;
            if (vars->fB4 != -1 && VAR_U8(vars, 0xBD)) {
                HomingRocketMessage m;
                m.team = VAR_U8(vars, 0xB8);
                m.rocket_id = VAR_U8(vars, 0xB4);
                m.type = 3;
                if (online_session_state_pal.f258 == 0) {
                    dme_send_app(online_session_state_pal.f7F8, online_session_state_pal.f8, -1, homing_rocket_dme_message_type[0], 3, &m);
                }
                VAR_U8(vars, 0xBC) = 3;
            }
        }
        func_L01_0040FBE8(arg0, &pos, &off.q, len);
    } else {
        vu0_q *m;
        vu0_q front;

        projectile_path_follow_ground(vars->path, &vars->forward, 0, 0);
        front = vars->forward;
        m = arg0->fC0;
        side = vu0_cross_xyz(front, up, front);
        vu0_normalize(&side);
        m[0] = front;
        m[1] = side;
        m[2] = vu0_cross_xyz(side, front, side);
    }
    if (target != 0) {
        store3(vars->f40, pos);
    }
    ((s32 *)arg0->fC0)[3] = 0;
    ((s32 *)arg0->fC0)[7] = 0;
    ((s32 *)arg0->fC0)[11] = 0;
    if (arg0->f20 == 2) {
        vars->f58 = 0.05f;
    }
    move = arg0->fC0[0];
    move = vu0_scale_xyz(move, vu0_load_x(vars->f58));
    arg0->f10 = vu0_add_xyz(arg0->f10, move);
    if (VAR_U8(vars, 0xBC) == 2) {
        f32 before = distance(start, pos);
        f32 after = distance(arg0->f10, pos);
        f32 span = length(move);
        if (isPast(before, after, span)) {
            *(vu0_q *)&trace_result.f20 = pos;
            trace_result.f1C = -1;
            trace_result.f18 = target;
            reached = 1;
        }
    }
    if (isOutside(arg0->f10)) {
        projectile_path_release(vars->path);
        homing_rocket_release_team_slot(arg0);
        moby_delete_pal(arg0);
        return;
    }
    homing_rocket_get_tail_position_level(arg0, &trail);
    {
        Trail *tr = &rocket_trail_points[vars->f6C];
        s32 i;
        for (i = 3; i > 0; i--) {
            tr->row[i] = tr->row[i - 1];
        }
        tr->row[0] = trail;
    }
    {
        s32 kind = 4;
        if (camera_test_sphere(set_one_w(arg0->f10), 96.0f, &floor) != -1) {
            if (floor < 1024.0f) {
                kind = 1;
            } else if (floor < 4096.0f) {
                kind = 2;
            } else {
                kind = 3;
            }
        }
        vars->f67++;
        if (kind < 4) {
            if (vars->f67 >= 4) {
                callback_list_append_pal(&draw_callbacks, homing_rocket_draw_tail_effects, arg0);
            }
            homing_rocket_lay_exhaust_trail(arg0, start, kind);
        }
    }

    switch (arg0->f20) {
    case 1: {
        Event *evp;
        {
        Event ev;

        ev.moby = arg0;
        if (multiplayer_match_mode == 1) {
            ev.flags = 0x81801;
        } else {
            ev.flags = 0x81800;
        }
        if (multiplayer_match_mode == 1 && target != 0) {
            ev.damage = weapon_get_distance_damage(player, 4, 5.0f, length(vu0_sub_xyz(target->f10, arg0->f10)), 0.0f);
        } else {
            ev.damage = weapon_get_level_value(*(s32 *)(vars->owner + 0x26E4), 4, 0, (s32)((Player *)player)->damage_multiplier);
        }
        ev.d0 = 1;
        ev.dir = vu0_resize_at(&move, 1.5f);
        ev.dir = vu0_set_w(ev.dir, vu0_w_bits(0x45AFDF66));
        ev.b8 = 3;
        ev.b9 = func_0054A290__pal(4, 0)->f2F;
        if (multiplayer_match_mode == 1) {
            ev.b9 = 3;
        }
        ev.cls = arg0->fBC;
        ev.d8 = vars->fA4;
        id = alpha_mod_installed_count(*(s32 *)(vars->owner + 0x26E4), 4, 4);
        if (id > 0) {
            ev.flags |= 0x20;
            ev.b9 += id;
            ev.dir = vu0_scale_xyz(ev.dir, vu0_float_x(id * damage_bonus_per_mod + 1.0f));
        }
        if (weapon_get_omega_mod(*(s32 *)(vars->owner + 0x26E4), 4) == 3) {
            ev.flags |= 0x800000;
        }
        if (weapon_get_omega_mod(*(s32 *)(vars->owner + 0x26E4), 4) == 7) {
            ev.flags |= 0x80;
        }
        if (weapon_get_omega_mod(*(s32 *)(vars->owner + 0x26E4), 4) == 8) {
            ev.flags |= 0x40;
        }
        if (weapon_get_omega_mod(*(s32 *)(vars->owner + 0x26E4), 4) == 6) {
            ev.flags |= 0x100;
        }
        if (weapon_get_omega_mod(*(s32 *)(vars->owner + 0x26E4), 4) == 5) {
            ev.flags |= 0x400;
        }
        mode = 0;
        other = *(Obj **)(vars->owner + 0x2EF0);
        if (homing == 0) {
            mode = 2;
        } else if (VAR_U8(vars, 0xBC) == 3) {
            other = target;
        }
        evp = &ev;
        if (weapon_get_omega_mod(*(s32 *)(vars->owner + 0x26E4), 4) == 2) {
            evp = 0;
        }
        if (reached || trace(*(s32 *)(vars->owner + 0x2F10), &start, &arg0->f10, mode, other, evp) != 0
            || trace(*(s32 *)(vars->owner + 0x2F10), &start, &arg0->f10, 4, other, evp) != 0) {
            other = 0;
            normal = *(vu0_q *)&trace_result.f40;
            vu0_normalize(&normal);
            vars->f80 = normal;
            if (target != 0 && weapon_get_omega_mod(*(s32 *)(vars->owner + 0x26E4), 4) != 2 && ev.damage > 0.0f
                && (reached || trace_result.f18 == target)) {
                vars->f4C = 1;
                moby_damage_queue(target, &ev);
            }
            if (trace_result.f18 != 0 && weapon_get_omega_mod(*(s32 *)(vars->owner + 0x26E4), 4) == 2) {
                Motion *m = moby_get_motion_vars_pal(trace_result.f18);

                if (m == 0 && trace_result.f18->fB8 != 0) {
                    m = moby_get_motion_vars_pal(trace_result.f18->fB8);
                    if (m == 0 || m->f5C != trace_result.f18) {
                        m = 0;
                    }
                }
                if (m != 0 && (m->f0 & 0x8000)) {
                    m = 0;
                }
                if (m != 0 || trace_result.f18->f24->kind == 0xD) {
                    if (m == 0) {
                        vars->f30 = trace_result.f18;
                        vars->f34 = 0;
                    } else if (m->f5C == trace_result.f18) {
                        vars->f30 = trace_result.f18->fB8;
                        vars->f34 = trace_result.f18;
                    } else {
                        vars->f30 = trace_result.f18;
                        vars->f34 = m->f5C;
                    }
                    vars->f80 = vu0_scale_xyz(up, vu0_const_x(0xBF800000));
                    vars->f20 = vars->forward;
                    func_00474368(arg0, 2, -1);
                } else if (trace_result.f18->fBC != 0x2084) {
                    func_00474368(arg0, 4, -1);
                }
            } else if (trace_result.f18 == 0 || trace_result.f18->fBC != 0x2084) {
                func_00474368(arg0, 4, -1);
            }
            if (arg0->f20 == 4 && trace_result.f18 != 0) {
                if (trace_result.f18 != *(Obj **)(vars->owner + 0x2EF0) && trace_result.f18 != arg0->fB8) {
                    arg0->f10 = *(vu0_q *)&trace_result.f20;
                    other = arg0;
                    if (trace_result.f18 == target) {
                        vars->f4C = 1;
                    }
                }
                vars->target = trace_result.f18;
            } else if (trace_result.f1C > 0 && (trace_result.f18 == 0 || trace_result.f18->fBC != 0x2084)) {
                arg0->f10 = *(vu0_q *)&trace_result.f20;
            }
        }
        if (arg0->f67 == 0 && VAR_U8(vars, 0xBC) == 1) {
            ground = 1;
            func_00474368(arg0, 4, -1);
            *(vu0_q *)&trace_result.f20 = arg0->f10;
            trace_result.f1C = -1;
            trace_result.f18 = arg0;
        }
        if (VAR_U8(vars, 0xBE) && VAR_U8(vars, 0xBC) == 2) {
            func_00474368(arg0, 4, -1);
            *(vu0_q *)&trace_result.f20 = pos;
            trace_result.f18 = target;
            trace_result.f1C = -1;
        }
        }
        break;
    }
    case 2:
        if (vars->f30 == 0 || vars->f30->f20 == 0xFE || (vars->f30->f20 == 0xFD || moby_get_motion_vars_pal(vars->f30) == 0) || (moby_get_motion_vars_pal(vars->f30)->f4 & 0x100)) {
            func_00474368(arg0, 4, -1);
        } else {
            Entry entry;

            entry = *func_L00_00705200(2);
            charge_attached_update(arg0, vars, (entry.f26 * 5 + 2) / 6, 1, 3, 4, 1);
        }
        vars->f3C++;
        break;
    case 3:
        if (vars->f30 == 0 || vars->f30->f20 == 0xFE || (vars->f30->f20 == 0xFD || moby_get_motion_vars_pal(vars->f30) == 0) || (moby_get_motion_vars_pal(vars->f30)->f4 & 0x100) || (vars->f30->f34 & 1)) {
            func_00474368(arg0, 4, -1);
        } else {
            Entry entry;

            entry = *func_L00_00705200(2);
            moby_timed_attachment_update(arg0, vars, (entry.f26 * 5 + 2) / 6, 4, 1);
            vars->f3C++;
            if (vars->f3C % 25 == 0) {
                moby_damage_queue_hit_pal(vars->f30, arg0, entry.f28 * 30.0f / entry.f26, 0x20800, arg0->f10, 0);
            }
        }
        break;
    case 4:
        if (vars->fB4 != -1) {
            HomingRocketMessage m;
            if (VAR_U8(vars, 0xBD)) {
                m.rocket_id = VAR_U8(vars, 0xB4);
                m.team = VAR_U8(vars, 0xB8);
                m.type = vars->f4C ? 2 : 4;
                if (online_session_state_pal.f258 == 0) {
                    dme_send_app(online_session_state_pal.f7F8 | 0x40, online_session_state_pal.f8, -1, homing_rocket_dme_message_type[0], 3, &m);
                }
            } else if ((u32)vars->fB8 == (u32)online_session_state_pal.f10) {
                if (vars->f4C) {
                    m.rocket_id = VAR_U8(vars, 0xB4);
                    m.team = VAR_U8(vars, 0xB8);
                    m.type = 2;
                    if (online_session_state_pal.f258 == 0) {
                        dme_send_app(online_session_state_pal.f7F8, online_session_state_pal.f8, -1, homing_rocket_dme_message_type[0], 3, &m);
                    }
                } else {
                    m.rocket_id = VAR_U8(vars, 0xB4);
                    m.team = VAR_U8(vars, 0xB8);
                    m.type = 1;
                    if (online_session_state_pal.f258 == 0) {
                        dme_send_app(online_session_state_pal.f7F8, online_session_state_pal.f8, -1, homing_rocket_dme_message_type[0], 3, &m);
                    }
                }
            }
        }
        sound_play_moby_pal(0, 0, arg0);
        facing = gravity_get_direction(arg0->f10, 1);
        {
            s32 blast = 1;
            if (trace_result.f18 != 0 && trace_result.f1C <= 0) {
                away = step = vu0_sub_xyz(*(vu0_q *)(vars->owner + 0x2CD0), arg0->f10);
                vu0_normalize(&away);
            } else {
                surface = *(vu0_q *)&trace_result.f40;
                vu0_normalize(&surface);
                step = surface;
                if (fabs_asm(dot(step, facing)) >= 0.1f) {
                    blast = 0;
                }
            }
            if (blast) {
                collision_ground_height(arg0->f10, 0, 0, 0.5f, 32.0f);
            }
        }
        {
            s32 size = player_update_effect_detail_rating(player);
            explosion_spawn(arg0->f10, 1, size * 5, size * 4, size * 4, size * 4, (s16)(size * 7), 2, 0.55f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_L00_00222390);
        }
        rocket_burst(arg0, &facing, 0, 0);
        projectile_path_release(vars->path);
        homing_rocket_release_team_slot(arg0);
        moby_delete_pal(arg0);
        return;
    }
    arg0->f6A++;
    {
        f32 reachable = isGuided(vars->owner) ? 128.0f : 75.0f;
        if (arg0->f20 != 3 && (timer_tick_short(&vars->f64) != 0
            || isFar(arg0->f10, *(vu0_q *)(vars->owner + 0xA0), reachable))) {
            if (vars->fB4 != -1 && VAR_U8(vars, 0xBD)) {
                HomingRocketMessage m;
                m.rocket_id = VAR_U8(vars, 0xB4);
                m.team = VAR_U8(vars, 0xB8);
                m.type = 4;
                if (online_session_state_pal.f258 == 0) {
                    dme_send_app(online_session_state_pal.f7F8, online_session_state_pal.f8, -1, homing_rocket_dme_message_type[0], 3, &m);
                }
            }
            sound_play_moby_pal(0, 0, arg0);
            facing2 = gravity_get_direction(arg0->f10, 1);
            {
                s32 blast = 1;
                if (trace_result.f18 != 0 && trace_result.f1C <= 0) {
                    away2 = step = vu0_sub_xyz(*(vu0_q *)(vars->owner + 0x2CD0), arg0->f10);
                    vu0_normalize(&away2);
                } else {
                    surface2 = *(vu0_q *)&trace_result.f40;
                    vu0_normalize(&surface2);
                    step = surface2;
                    if (fabs_asm(dot(step, facing2)) >= 0.1f) {
                        blast = 0;
                    }
                }
                if (blast) {
                    collision_ground_height(arg0->f10, 0, 0, 0.5f, 32.0f);
                }
            }
            explosion_spawn(arg0->f10, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 2, 0.55f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_L00_00222390);
            rocket_burst(arg0, &facing2, other, ground);
            projectile_path_release(vars->path);
            homing_rocket_release_team_slot(arg0);
            moby_delete_pal(arg0);
        }
    }
}
