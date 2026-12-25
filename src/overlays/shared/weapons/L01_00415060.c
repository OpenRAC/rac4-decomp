/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x266D];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    s32 f26E4;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *f2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2FB0 - 0x2F18];
    f32 f2FB0;
} Player;

typedef struct {
    vu0_q f0;
    u8 pad10[0x41 - 0x10];
    u8 f41;
    u8 pad42[0x49 - 0x42];
    u8 f49;
    u8 pad4A;
    u8 f4B;
    u8 pad4C[0x64 - 0x4C];
    Player *f64;
    Moby *f68;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 cls;
};

typedef struct {
    vu0_q f0;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 f1C;
    s32 f20;
} Damage;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    u8 pad1C[4];
    vu0_q f20;
} Hit;

typedef struct {
    u32 id;
} Guber;

typedef struct {
    u8 pad0[0x2F];
    u8 f2F;
} Item;

typedef struct {
    u8 pad0[0x104];
    s32 hits[20];
    s32 misses[83];
} Stats;

extern Stats hero_stats[];
extern s32 D_0021E824;
extern u32 D_00220620;
extern u32 D_00220628;
extern f32 damage_bonus_per_mod;
extern Hit trace_result;
extern Player *hero_pointers[];
extern vu0_q D_00395410[];
extern Moby *D_003954B0[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, Damage *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_damage_queue_hit(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern Guber *func_005112C8(Moby *);
extern f32 func_00548478(s32, s32, s32, s32);
extern Item *weapon_def_get(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 func_0054A7E0(s32, s32);
extern s32 func_L00_005E8130(Moby *);
extern s32 func_L01_00414D30(Moby *, vu0_q, vu0_q);
extern void func_L01_00415A50(Moby *, vu0_q *);
extern void func_L01_00415EC0(Moby *, Moby *);
extern void func_L01_00416110(Moby *, vu0_q);

typedef struct {
    vu0_q q;
} Point;

/* The team of a player, -1 if there is none. */
static __inline__ s32 team_of(s32 index) {
    if (index >= 0) {
        Player *player = hero_pointers[index];

        index = player ? player->f2F14 : -1;
    } else {
        index = -1;
    }
    return index;
}

/* The player that an object belongs to, 0 for none. */
static __inline__ Guber *player_of(Moby *moby) {
    Guber *object = func_005112C8(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->id & D_00220628) >> D_00220620) == 0 ? object : 0;
    }
    return player;
}

/* Whether the last hit was on one of the switches that a shot sets off. */
static __inline__ s32 on_switch(Hit *hit) {
    Moby *moby = hit->f18;
    s32 valid = 0;

    if (moby != 0 && moby->f20 != 0xFE && moby->f20 != 0xFD && (moby->cls == 0x186D || moby->cls == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for something between two points and sets it off when it is a switch. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 player) {
    s32 hit;

    func_004EE000(team_of(player));
    hit = coll_test_line(from, to, 2, 0, 0);
    if (hit) {
        if (on_switch(&trace_result)) {
            Moby *other = trace_result.f18;

            if ((u8)(other->f20 ^ 3) == 0) {
                moby_set_state(other, 4, -1);
            }
        }
    }
    func_004EE150();
    return hit;
}

/* Where the last hit was. */
static __inline__ vu0_q *hit_point(void) {
    return &trace_result.f20;
}

/* Counts a shot that hit. */
static __inline__ void count_hit(s32 player, s32 weapon) {
    if (player < 2) {
        hero_stats[player].hits[weapon]++;
    }
}

/* Counts a shot that missed. */
static __inline__ void count_miss(s32 player, s32 weapon) {
    if (player < 2) {
        hero_stats[player].misses[weapon]++;
    }
}

/* Moves a shot from a point to where the moby is now and lets it hit what is on the way: every moby along the line, or
 * online only the first one. Returns whether the shot ends here. */
s32 func_L01_00415060(Moby *moby, vu0_q *start) {
    Vars *vars = moby->vars;
    Damage damage;
    vu0_q path;
    vu0_q way;
    Point from;
    Point to;
    Damage *query;
    vu0_q place;
    s32 flags;
    s32 power;

    damage.f10 = moby;
    damage.f14 = 0x801;
    if (vars->f41 != 0) {
        damage.f14 = 0x2000801;
    }
    damage.f1C = func_00548478(vars->f64->f26E4, 5, 0, vars->f64->f2FB0);
    damage.f20 = 1;
    damage.f0 = vars->f0;
    vu0_normalize(&damage.f0);
    damage.f0 = vu0_set_w(damage.f0, vu0_w_bits(0x45AFDF66));
    damage.f18 = 1;
    damage.f19 = weapon_def_get(5, 0)->f2F;
    damage.f1A = moby->cls;
    power = alpha_mod_installed_count(vars->f64->f26E4, 5, 4);
    if (power > 0) {
        damage.f14 |= 0x20;
        damage.f19 += power;
        damage.f0 = vu0_scale_xyz(damage.f0, vu0_float_x(power * damage_bonus_per_mod + 1.0f));
    }
    if (func_0054A7E0(vars->f64->f26E4, 5) == 3) {
        damage.f14 |= 0x800000;
    }
    if (func_0054A7E0(vars->f64->f26E4, 5) == 7) {
        damage.f14 |= 0x80;
    }
    if (func_0054A7E0(vars->f64->f26E4, 5) == 8) {
        damage.f14 |= 0x40;
    }
    if (func_0054A7E0(vars->f64->f26E4, 5) == 6) {
        damage.f14 |= 0x100;
    }
    if (func_0054A7E0(vars->f64->f26E4, 5) == 5) {
        damage.f14 |= 0x400;
    }
    place = moby->pos;
    query = 0;
    func_004EE000(vars->f64->f2F14);
    if (vars->f49 != 0) {
        query = &damage;
    }
    path = vu0_sub_xyz(place, *start);
    vu0_normalize(&path);
    from.q = *start;
    to.q = moby->pos;
    way = path;
    flags = 0x801;
    if (func_0054A7E0(vars->f64->f26E4, 5) == 3) {
        flags = 0x800801;
    }
    if (func_0054A7E0(vars->f64->f26E4, 5) == 7) {
        flags |= 0x80;
    }
    if (func_0054A7E0(vars->f64->f26E4, 5) == 8) {
        flags |= 0x40;
    }
    if (func_0054A7E0(vars->f64->f26E4, 5) == 6) {
        flags |= 0x100;
    }
    if (func_0054A7E0(vars->f64->f26E4, 5) == 5) {
        flags |= 0x400;
    }
    if (D_0021E824 != 1) {
        s32 stopped = 0;
        s32 hit;
        s32 count;
        s32 i;
        vu0_q kept;

        hit = trace(&from.q, &to.q, vars->f64->f2F10);
        if (hit || (coll_test_line(&from.q, &to.q, 1, 0, 0) && trace_result.f18 != 0 && trace_result.f18->f20 != 0xFE &&
                    trace_result.f18->f20 != 0xFD && (trace_result.f18->cls == 0x2108 || trace_result.f18->cls == 0x2092))) {
            to.q = moby->pos = *hit_point();
            stopped = 1;
            func_L01_00416110(moby, way);
            func_L01_00415A50(moby, &to.q);
        }
        kept = moby->pos;
        count = func_L01_00414D30(moby, from.q, to.q);
        for (i = 0; i < count; i++) {
            Moby *target = D_003954B0[i];

            moby->pos = D_00395410[i];
            if (target == vars->f64->f2EF0) {
                continue;
            }
            if (target != vars->f68 && vars->f64->f266D == 0 && !func_L00_005E8130(target) &&
                (vars->f68 != 0 || player_of(target))) {
                continue;
            }
            func_005112C8(target);
            if (vars->f64 != 0 && vars->f64->f266D != 0 && vars->f49 != 0 && vars->f4B == 0) {
                func_L01_00415EC0(moby, target);
            }
            if (vars->f68 == 0 && vars->f64->f266D == 0 && target != 0) {
                f32 strength = func_00548478(vars->f64->f26E4, 5, 0, vars->f64->f2FB0);

                moby_damage_queue_hit(target, moby, flags, strength, moby->pos, damage.f0);
            }
            moby_damage_queue_hit(target, moby, damage.f14, damage.f1C, moby->pos, damage.f0);
            func_L01_00416110(moby, way);
        }
        if (D_0021E824 != 1) {
            if (count != 0) {
                count_hit(vars->f64->f2F10, 5);
            } else {
                count_miss(vars->f64->f2F10, 5);
            }
        }
        func_004EE150();
        moby->pos = kept;
        if (stopped) {
            return 1;
        }
    } else if (coll_test_line(&from.q, &to.q, 0, vars->f64->f2EF0, query)) {
        if (trace_result.f18 == 0 || trace_result.f18 == vars->f68 || vars->f64->f266D != 0 ||
            func_L00_005E8130(trace_result.f18) || (vars->f68 == 0 && !player_of(trace_result.f18))) {
            vu0_q point = *hit_point();
            vu0_q spot;
            vu0_q back = point;
            s32 is_player;

            point = vu0_add_xyz(point, vu0_scale_xyz(way, vu0_lit_x(0.5f)));
            back = vu0_add_xyz(back, vu0_scale_xyz(way, vu0_lit_x(-0.25f)));
            moby->pos = point;
            spot = back;
            is_player = player_of(trace_result.f18) != 0;
            if (vars->f64 != 0 && vars->f64->f266D != 0 && vars->f49 != 0 && vars->f4B == 0) {
                func_L01_00415EC0(moby, trace_result.f18);
            }
            if (vars->f68 == 0 && vars->f64->f266D == 0 && trace_result.f18 != 0) {
                f32 strength = func_00548478(vars->f64->f26E4, 5, 0, vars->f64->f2FB0);

                moby_damage_queue_hit(trace_result.f18, moby, flags, strength, trace_result.f20, damage.f0);
                if (D_0021E824 != 1) {
                    count_hit(vars->f64->f2F10, 5);
                }
            } else {
                count_miss(vars->f64->f2F10, 5);
            }
            func_L01_00416110(moby, way);
            func_L01_00415A50(moby, &spot);
            func_004EE150();
            if (!is_player) {
                sound_play_moby(0, 0, moby);
            }
            return 1;
        }
    }
    func_004EE150();
    return 0;
}
