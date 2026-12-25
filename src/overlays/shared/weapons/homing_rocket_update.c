/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x1A80 - 0xB0];
    vu0_q f1A80;
    u8 pad1A90[0x1AE0 - 0x1A90];
    s32 f1AE0;
    u8 pad1AE4[0x2318 - 0x1AE4];
    s32 f2318;
    u8 pad231C[0x26E4 - 0x231C];
    s32 f26E4;
    u8 pad26E8[0x2CD0 - 0x26E8];
    vu0_q f2CD0;
    u8 pad2CE0[0x2EF0 - 0x2CE0];
    Moby *f2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2FB0 - 0x2F18];
    f32 f2FB0;
} Player;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    Moby *f30;
    Moby *f34;
    s32 f38;
    s16 f3C;
    s16 f3E;
    f32 f40[3];
    u8 f4C;
    u8 pad4D[3];
    Moby *f50;
    s32 f54;
    f32 f58;
    u8 pad5C[8];
    s16 f64;
    u8 f66;
    u8 f67;
    s32 f68;
    s32 f6C;
    vu0_q f70;
    vu0_q f80;
    vu0_q f90;
    s32 fA0;
    s32 fA4;
    Player *fA8;
    s32 fAC;
    f32 fB0;
    s32 fB4;
    s32 fB8;
    u8 fBC;
    u8 fBD;
    u8 fBE;
    u8 fBF;
} Vars;

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Class;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[2];
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *fAC;
    u8 padB0[8];
    Moby *fB8;
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
};

typedef struct {
    f32 f0;
    u8 pad4[0x10];
    f32 f14;
} Health;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x5C - 8];
    Moby *f5C;
} Motion;

typedef struct {
    s32 f0[9];
    s16 f24;
    s16 f26;
    f32 f28;
    s32 f2C[3];
} Entry;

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
    s32 f2C;
} Damage;

typedef struct {
    u8 pad00[0x2F];
    u8 f2F;
} Item;

/* What the last trace hit. */
typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    s32 f1C;
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
} Hit;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
} Message;

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x258 - 0x14];
    s32 f258;
    u8 pad25C[0x7F8 - 0x25C];
    u8 f7F8;
} Link;

typedef struct {
    u8 on;
} Flag;

extern f32 damage_bonus_per_mod;
extern Link online_session_state;
extern s32 D_00212100[];
extern s32 game_frame_count;
extern s32 D_0021E824;
extern u8 draw_callbacks[4];
extern s32 D_00222B50[2];
extern Hit trace_result;
extern Player *hero_pointers[];
extern vu0_q rocket_trail_points[][4];

extern void dme_send_app(s32, s32, s32, s32, s32, Message *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_00421CC8(Moby *, Vars *, s16, s32, s32, s32, s32);
extern void func_00422130(Moby *, Vars *, s16, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, Damage *);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_short(s16 *);
extern void moby_delete(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern void moby_damage_queue_hit(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern Motion *func_004765F0(Moby *);
extern Health *func_00476690(Moby *);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_004EA8B0(s32);
extern void func_004EA8D0(s32, vu0_q *, s32, s32);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern f32 func_00548478(s32, s32, s32, s32);
extern Item *weapon_def_get(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 func_0054A7E0(s32, s32);
extern s32 func_0054A810(s32, s32);
extern void func_L00_00584BA8(Moby *, vu0_q *);
extern Entry *func_L00_00701468(s32);
extern void func_L01_0040B9B0(Moby *);
extern void func_L01_0040C5E8(Moby *, vu0_q, vu0_q, f32, f32, f32);
extern void func_L01_0040E5B8(Moby *, vu0_q *, Moby *, s32);
extern void func_L01_0040ECC0(Moby *, vu0_q, s32);
extern void func_L01_0040EF90(Moby *);
extern void func_L01_0040F0B0(Moby *, vu0_q *, vu0_q *, f32);
extern f32 func_L01_0063AEE8(Player *, s32, f32, f32, f32);
extern s32 func_L01_00677E70(Player *);

/* Returns 1 when a is greater than b. */
static __inline__ s32 is_far(f32 a, f32 b) {
    return b < a;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Returns the dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    return vu0_stored_x(vu0_sum_xyz(vu0_mul(a, b), vu0_ones()));
}

/* Returns the dot product of two vectors, summed on the low lanes. */
static __inline__ f32 dot_lo(vu0_q a, vu0_q b) {
    return vu0_stored_x(vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones()));
}

/* The length of v on the ground. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Returns the distance between two points on the ground. */
static __inline__ f32 flat_distance(vu0_q from, vu0_q to) {
    return flat_length(vu0_sub_xyz(to, from));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q from, vu0_q to) {
    return length(vu0_sub_xyz(to, from));
}

/* Returns 1 when a value went down by less than the step. */
static __inline__ s32 is_nearer(f32 was, f32 now, f32 step) {
    return was - now < step;
}

/* Whether a player steers the shot by hand. */
static __inline__ s32 is_guiding(Player *player) {
    Flag guiding;

    guiding.on = 0;
    if (player != 0 && player->f26E4 != 0 && func_0054A810(player->f26E4, 4) == 1) {
        guiding.on = player->f1AE0 != 0;
    }
    return guiding.on;
}

/* Whether what was hit is alive and of one of two kinds. */
static __inline__ s32 is_target(Hit *hit) {
    Moby *moby = hit->f18;
    s32 valid = 0;

    if (moby != 0 && moby->f20 != 0xFE && moby->f20 != 0xFD && (moby->fBC == 0x186D || moby->fBC == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Returns 1 when the moby is in the given state. */
static __inline__ s32 in_state(Moby *moby, s32 state) {
    return (u8)(moby->f20 ^ state) == 0;
}

/* Hands damage to what lies between two points. */
static __inline__ s32 strike(s32 index, vu0_q *from, s32 mode, Moby *skip, Damage *damage, vu0_q *to) {
    s32 hit;

    if (index >= 0) {
        Player *player = hero_pointers[index];

        index = player ? player->f2F14 : -1;
    } else {
        index = -1;
    }
    func_004EE000(index);
    hit = coll_test_line(from, to, mode, skip, damage);
    if (hit) {
        if (is_target(&trace_result) && in_state(trace_result.f18, 3)) {
            moby_set_state(trace_result.f18, 4, -1);
        }
    }
    func_004EE150();
    return hit;
}

/* Makes a moby at a point the last thing hit. */
static __inline__ void set_hit(Moby *moby, vu0_q point) {
    vu0_q *at = &trace_result.f20;

    *at = point;
    trace_result.f18 = moby;
    trace_result.f1C = -1;
}

/* Returns the normal of the last trace hit. */
static __inline__ vu0_q *hit_normal(void) {
    return &trace_result.f40;
}

/* Sends a message about a shot to the other players. */
static __inline__ void post(Message *message, s32 flags) {
    Link *link = &online_session_state;

    if (link->f258 == 0) {
        dme_send_app(link->f7F8 | flags, link->f8, -1, D_00212100[0], 3, message);
    }
}

/* Sends a shot message of the given type. */
static __inline__ void send(Vars *vars, s32 type) {
    Message message;

    message.f0 = vars->fB4;
    message.f2 = vars->fB8;
    message.f1 = type;
    post(&message, 0);
}

/* Sends a shot message of the given type, filling the fields in another order. */
static __inline__ void send_lost(Vars *vars, s32 type) {
    Message message;

    message.f2 = vars->fB8;
    message.f0 = vars->fB4;
    message.f1 = type;
    post(&message, 0);
}

/* Tells whether the shot hit its target. */
static __inline__ void send_result(Vars *vars) {
    Message message;

    message.f0 = vars->fB4;
    message.f2 = vars->fB8;
    message.f1 = vars->f4C ? 2 : 4;
    post(&message, 0x40);
}

/* Whether a point is outside of the world. */
static __inline__ s32 is_outside(vu0_q p) {
    s32 outside = 0;

    if (vec_x(p) < 2.0f || 1021.0f < vec_x(p) || vec_y(p) < 2.0f || 1021.0f < vec_y(p) || vec_z(p) < 2.0f || 1021.0f < vec_z(p)) {
        outside = 1;
    }
    return (u8)outside;
}

/* Returns the three floats at p as a vector. */
static __inline__ vu0_q load_point(const f32 *p) {
    vu0_q xy = vu0_load_pair(p[0], p[1]);
    vu0_q zw = vu0_load_pair(p[2], 0);
    return pcpyld_asm(zw, xy);
}

/* Adds a vector in memory to a vector. */
static __inline__ vu0_q add_at(vu0_q v, const vu0_q *a) {
    return vu0_add_xyz(v, *a);
}

/* Stores x, y and z of a vector as three floats. */
static __inline__ void store_point(f32 *p, vu0_q v) {
    p[0] = vec_x(v);
    p[1] = vec_y(v);
    p[2] = vec_z(v);
}

/* Returns the cross product of b and a. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

#define dot_a(a, b, acc) vu0_stored_x(vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc))
#define length_a(v, acc) length_s(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc))
/* Returns the square root of a sum held in a vector. */
static __inline__ f32 length_s(vu0_q sum) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The up direction for the burst of a shot; the shot is set on the ground unless it hit a slope. */
#define BURST_UP(up)                                                                                                   \
    up = func_0047ACC0(moby->f10, 1); snap = 1; \
    if (D_00242340.f18 != 0 && D_00242340.f1C <= 0) {                                                                  \
        vu0_q away; \
        way = vu0_sub_xyz(vars->fA8->f2CD0, moby->f10); \
        away = way; \
        vu0_normalize(&away); \
    } else {                                                                                                           \
        vu0_q normal = *hit_normal();                                                                                  \
        vu0_normalize(&normal);                                                                                        \
        way = normal; \
        if (0.1f <= fabs_asm(dot_lo(way, up))) {                                                                          \
            snap = 0;                                                                                                  \
        }                                                                                                              \
    }                                                                                                                  \
    if (snap) {                                                                                                        \
        func_00473FE8(moby->f10, 0, 0, 0.5f, 32.0f);                                                                   \
    }

/* Takes a shot out of the game. */
static __inline__ void finish(Moby *moby, Vars *vars) {
    func_004EA8B0(vars->fA0);
    func_L01_0040B9B0(moby);
    moby_delete(moby);
}

/* The number of a shot that the other players know, -1 without one. */
static __inline__ s32 load_id(const s32 *id) {
    return *id;
}

/* Updates a homing shot: steers it at its target or by its owner's hand, moves it, hands damage to what it meets, sticks
 * to it or bursts, and tells the other players. */
void homing_rocket_update(Moby *moby) {
    Vars *vars = moby->fAC;
    Moby *skip = 0;
    Player *player = vars->fA8;
    Moby *target = vars->f50;
    vu0_q before;
    vu0_q aim;
    vu0_q up;
    vu0_q way;
    vu0_q velocity;
    vu0_q spot;
    s32 can;
    s32 hit;
    s32 spent;
    f32 limit, tip, rate, size;
    f32 range;

    if (moby->f20 == 0) {
        vars->f4C = 0;
        moby_set_state(moby, 1, -1);
    }
    before = moby->f10;
    can = 1;
    up = func_0047ACC0(before, 1);
    if (target != 0) {
        Health *health = func_00476690(target);

        if (vars->fBC != 2 && (target->f20 == 0xFE || (target->f20 == 0xFD || (health != 0 && health->f0 <= 0.0f)))) {
            vars->f50 = 0;
            target = 0;
        } else {
            aim = target->f10;
            if (health != 0) {
                aim = vu0_add_xyz(aim, vu0_scale_xyz(target->fC0[2], vu0_load_x(health->f14)));
            }
        }
    }
    hit = 0;
    spent = 0;
    if (vars->fB4 != -1 && vars->fBD == 0 && vars->fBF == 0 && vars->fBC != 2 && vars->fBC != 4) {
        can = 0;
    }
    way = vu0_sub_xyz(vars->fA8->f1A80, moby->f10);
    size = dot(way, way);
    limit = 2.0f;
    tip = 0.01872f;
    rate = 40.0f;
    if (target == 0 && 0.0f < size && vars->fA8->f2318 == 4 && is_guiding(player)) {
        f32 cosine = dot_lo(vars->f70, way);

        if (size < 40.0f) {
            rate += (40.0f - size) / 40.0f * 35.0f;
        }
        func_L01_0040C5E8(moby, way, up, cosine, rate, 0.01872f);
    }
    if (target != 0 && ((game_frame_count & 3) || (vars->fBC == 2 && vars->fBD == 0)) && vars->f64 <= 0x128 && (s8)target->f20 >= 0 &&
        vars->f66 != 0) {
        vu0_q moved;
        s32 id, none;
        vu0_q step;
        f32 cosine, far, speed; s32 kind; s32 acc;

        moved = vu0_sub_xyz(aim, load_point(vars->f40));
        step = vu0_add_xyz(aim, moved);
        step = add_at(step, &vars->f90);
        step = vu0_sub_xyz(step, moby->f10);
        if (load_id(&vars->fB4) != -1 && vars->fBD == 0) {
            switch (vars->fBC) {
            case 2:
                limit = -7.0f;
                tip = 18.849556f;
                rate = 10800.0f;
                can = 1;
                break;
            case 3:
                limit = 7.0f;
                break;
            case 4:
                limit = 7.0f;
                can = 1;
                break;
            }
        }
        cosine = dot_a(vars->f70, step, acc); far = length_a(step, acc);
        size = distance(moby->f10, aim);
        speed = length(moved);
        if (limit < cosine && far != 0.0f && speed != 0.0f) {
            func_L01_0040C5E8(moby, step, up, cosine, rate, tip);
            if (size <= vars->f58 && can && coll_test_line(&moby->f10, &aim, 0x1002, vars->fA8->f2EF0, 0) == 0) {
                set_hit(target, aim);
                hit = 1;
            }
        } else if (vars->fBC == 2 && vars->fBD == 0) {
            if (cosine < 0.0f || size <= vars->f58) {
                set_hit(target, aim);
                hit = 1;
            }
        } else if (vars->fBC == 0 && cosine < 0.0f) {
            vars->fBE = 1;
            if (vars->fB4 != -1 && vars->fBD != 0) {
                kind = 3; send_lost(vars, kind);
                vars->fBC = kind;
            }
        }
        func_L01_0040F0B0(moby, &aim, &moved, size);
    } else {
        func_004EA8D0(vars->fA0, &vars->f70, 0, 0);
        {
            vu0_q *m = moby->fC0;
            vu0_q front = vars->f70;
            vu0_q side = cross(up, front);
            vu0_normalize(&side);
            m[0] = front;
            m[1] = side;
            m[2] = cross(front, side);
        }
    }
    if (target != 0) {
        store_point(vars->f40, aim);
    }
    ((f32 *)&moby->fC0[0])[3] = 0;
    ((f32 *)&moby->fC0[1])[3] = 0;
    ((f32 *)&moby->fC0[2])[3] = 0;
    if (moby->f20 == 2) {
        vars->f58 = 0.05f;
    }
    velocity = moby->fC0[0];
    velocity = vu0_scale_xyz(velocity, vu0_load_x(vars->f58));
    moby->f10 = vu0_add_xyz(moby->f10, velocity);
    if (vars->fBC == 2) {
        if ((u8)is_nearer(distance(aim, before), distance(aim, moby->f10), length(velocity) * 0.5f)) {
            set_hit(target, aim);
            hit = 1;
        }
    }
    if (is_outside(moby->f10)) {
        finish(moby, vars);
        return;
    }
    func_L00_00584BA8(moby, &spot);
    {
        vu0_q *row = rocket_trail_points[vars->f6C];
        s32 kind;
        s32 i;
        f32 height;

        for (i = 3; i > 0; i--) {
            row[i] = row[i - 1];
        }
        row[0] = spot;
        kind = 4;
        if (func_0047BDC0(vu0_set_w(moby->f10, vu0_unit_r()), 96.0f, &height) != -1) {
            if (height < 1024.0f) {
                kind = 1;
            } else if (height < 4096.0f) {
                kind = 2;
            } else {
                kind = 3;
            }
        }
        vars->f67++;
        if (kind < 4) {
            if (vars->f67 >= 4) {
                callback_list_append(draw_callbacks, func_L01_0040EF90, moby);
            }
            func_L01_0040ECC0(moby, before, kind);
        }
    }
    switch (moby->f20) {
    case 1:
    {{
    Damage damage;
    Damage *given;
    s32 upgrades;
    s32 mode;

    damage.f10 = moby;
    damage.f14 = 0x81801;
    if (D_0021E824 == 1 && target != 0) {
        damage.f1C = func_L01_0063AEE8(player, 4, 5.0f, distance(moby->f10, target->f10), 0.0f);
    } else {
        damage.f1C = func_00548478(vars->fA8->f26E4, 4, 0, player->f2FB0);
    }
    damage.f20 = 1;
    damage.f0 = vu0_resize_at(&velocity, 1.5f);
    damage.f0 = vu0_set_w(damage.f0, vu0_w_bits(0x45AFDF66));
    damage.f18 = 3;
    damage.f19 = weapon_def_get(4, 0)->f2F;
    if (D_0021E824 == 1) {
        damage.f19 = 3;
    }
    damage.f1A = moby->fBC;
    damage.f28 = vars->fA4;
    upgrades = alpha_mod_installed_count(vars->fA8->f26E4, 4, 4);
    if (upgrades > 0) {
        damage.f14 |= 0x20;
        damage.f19 += upgrades;
        damage.f0 = vu0_scale_xyz(damage.f0, vu0_float_x(upgrades * damage_bonus_per_mod + 1.0f));
    }
    if (func_0054A7E0(vars->fA8->f26E4, 4) == 3) {
        damage.f14 |= 0x800000;
    }
    if (func_0054A7E0(vars->fA8->f26E4, 4) == 7) {
        damage.f14 |= 0x80;
    }
    if (func_0054A7E0(vars->fA8->f26E4, 4) == 8) {
        damage.f14 |= 0x40;
    }
    if (func_0054A7E0(vars->fA8->f26E4, 4) == 6) {
        damage.f14 |= 0x100;
    }
    if (func_0054A7E0(vars->fA8->f26E4, 4) == 5) {
        damage.f14 |= 0x400;
    }
    mode = 0;
    skip = vars->fA8->f2EF0;
    if (!can) {
        mode = 2;
    } else if (vars->fBC == 3) {
        skip = target;
    }
    given = &damage;
    if (func_0054A7E0(vars->fA8->f26E4, 4) == 2) {
        given = 0;
    }
    if (hit || strike(vars->fA8->f2F10, &before, mode, skip, given, &moby->f10) ||
        strike(vars->fA8->f2F10, &before, 4, skip, given, &moby->f10)) {
        vu0_q normal;

        skip = 0;
        normal = *hit_normal();
        vu0_normalize(&normal);
        vars->f80 = normal;
        if (target != 0 && func_0054A7E0(vars->fA8->f26E4, 4) != 2 && 0.0f < damage.f1C) {
            if (hit || trace_result.f18 == target) {
                vars->f4C = 1;
                moby_damage_queue(target, &damage);
            }
        }
        if (trace_result.f18 != 0 && func_0054A7E0(vars->fA8->f26E4, 4) == 2) {
            Motion *motion = func_004765F0(trace_result.f18);

            if (motion == 0 && trace_result.f18->fB8 != 0) {
                motion = func_004765F0(trace_result.f18->fB8);
                if (motion == 0 || motion->f5C != trace_result.f18) {
                    motion = 0;
                }
            }
            if (motion != 0 && (motion->f0 & 0x8000)) {
                motion = 0;
            }
            if (motion != 0 || trace_result.f18->f24->f46 == 13) {
                if (motion == 0) {
                    vars->f30 = trace_result.f18;
                    vars->f34 = 0;
                } else if (motion->f5C == trace_result.f18) {
                    vars->f30 = trace_result.f18->fB8;
                    vars->f34 = trace_result.f18;
                } else {
                    vars->f30 = trace_result.f18;
                    vars->f34 = motion->f5C;
                }
                vars->f80 = vu0_scale_xyz(up, vu0_const_x(0xBF800000));
                vars->f20 = vars->f70;
                moby_set_state(moby, 2, -1);
            } else if (trace_result.f18->fBC != 0x2084) {
                moby_set_state(moby, 4, -1);
            }
        } else if (trace_result.f18 == 0 || trace_result.f18->fBC != 0x2084) {
            moby_set_state(moby, 4, -1);
        }
        if (moby->f20 == 4 && trace_result.f18 != 0) {
            if (trace_result.f18 != vars->fA8->f2EF0 && trace_result.f18 != moby->fB8) {
                skip = moby;
                moby->f10 = trace_result.f20;
                if (trace_result.f18 == target) {
                    vars->f4C = 1;
                }
            }
            vars->f50 = trace_result.f18;
        } else if (trace_result.f1C > 0 && (trace_result.f18 == 0 || trace_result.f18->fBC != 0x2084)) {
            moby->f10 = trace_result.f20;
        }
    }
    if (moby->f67 == 0 && vars->fBC == 1) {
        spent = 1;
        moby_set_state(moby, 4, -1);
        set_hit(moby, moby->f10);
    }
    if (vars->fBE != 0 && vars->fBC == 2) {
        moby_set_state(moby, 4, -1);
        set_hit(target, aim);
    }
    }}
    break;
    case 2:
        if (vars->f30 == 0 || vars->f30->f20 == 0xFE || vars->f30->f20 == 0xFD || func_004765F0(vars->f30) == 0 || (func_004765F0(vars->f30)->f4 & 0x100)) {
            moby_set_state(moby, 4, -1);
        } else {
            {
            Entry entry = *func_L00_00701468(2);

            func_00421CC8(moby, vars, entry.f26, 1, 3, 4, 1);
            }
        }
        vars->f3C++;
        break;
    case 3:
        if (vars->f30 == 0 || vars->f30->f20 == 0xFE || vars->f30->f20 == 0xFD || func_004765F0(vars->f30) == 0 || (func_004765F0(vars->f30)->f4 & 0x100) || (vars->f30->f34 & 1)) {
            moby_set_state(moby, 4, -1);
        } else {
            {
            Entry entry = *func_L00_00701468(2);

            func_00422130(moby, vars, entry.f26, 4, 1);
            vars->f3C++;
            if (vars->f3C % 30 == 0) {
                moby_damage_queue_hit(vars->f30, moby, 0x20800, moby->f10, (vu0_q)0, entry.f28 * 30.0f / entry.f26);
            }
            }
        }
        break;
    case 4: {
        vu0_q above;
        s32 level;
        s32 snap;

        if (vars->fB4 != -1) {
            if (vars->fBD != 0) {
                send_result(vars);
            } else if (vars->fB8 == online_session_state.f10) {
                if (vars->f4C) {
                    send(vars, 2);
                } else {
                    send(vars, 1);
                }
            }
        }
        sound_play_moby(0, 0, moby);
        BURST_UP(above)
        level = func_L01_00677E70(player);
        explosion_spawn(moby->f10, 1, level * 5, level * 4, level * 4, level * 4, (s16)(level * 7), 2, 0.55f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
            0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
        func_L01_0040E5B8(moby, &above, 0, 0);
        finish(moby, vars);
        return;
    }
    }
    moby->f6A++;
    range = is_guiding(vars->fA8) ? 128.0f : 75.0f;
    if (moby->f20 != 3) {
        if (timer_tick_short(&vars->f64) || (u8)is_far(flat_distance(vars->fA8->fA0, moby->f10), range + 15.0f)) {
            vu0_q above;
            s32 snap;

            if (vars->fB4 != -1 && vars->fBD != 0) {
                send(vars, 4);
            }
            sound_play_moby(0, 0, moby);
            BURST_UP(above)
            explosion_spawn(moby->f10, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 2, 0.55f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
                0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
            func_L01_0040E5B8(moby, &above, skip, spent);
            finish(moby, vars);
        }
    }
}
