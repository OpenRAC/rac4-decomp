/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 index;
    s32 owner;
    u8 pad2F18[0x2FB0 - 0x2F18];
    f32 f2FB0;
} Player;

typedef struct {
    u8 pad0[0x3C];
    s16 f3C;
    u8 pad3E[0x50 - 0x3E];
    Moby *f50;
    u8 pad54[4];
    f32 speed;
    u8 pad5C[0x70 - 0x5C];
    vu0_q direction;
    vu0_q f80;
    u8 pad90[0xA4 - 0x90];
    s32 fA4;
    Player *player;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    u16 fBC;
    u8 padBE[2];
    vu0_q fC0;
};

typedef struct {
    s32 f0[9];
    s16 f24;
    s16 f26;
    f32 f28;
    f32 f2C;
    s32 f30[2];
} Entry;

typedef struct {
    s32 f0[6];
    f32 f18;
    s32 f1C[7];
} Level;

typedef struct {
    f32 f0[4];
    Moby *source;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 amount;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Damage;

typedef struct {
    u8 pad0[0x104];
    s32 hits[20];
    s32 misses[83];
} Stats;

extern Stats hero_stats[];
extern s32 game_frame_count;
extern s32 D_0021EE54;
extern Moby *sphere_hit_mobys[];
extern Player *D_003367B8[];
extern void func_0041FC28(vu0_q, vu0_q, vu0_q, Player *, s32, f32, s32);
extern void func_004222C8(Moby *, Vars *, s16, s32, s32);
extern void func_00429F80(Moby *, Player *, Vars *, s32, s32);
extern void func_0042BE18(Moby *, s32, vu0_q, s32, s32, s32, s32, f32, f32);
extern f32 func_00454208(f32, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern s32 func_005492C0(s32, s32);
extern f32 func_005499E0(s32, s32, s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 func_0054BD48(s32, s32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern Level *func_L00_007051E8(s32);
extern Entry *func_L00_00705200(s32);
extern void func_L01_0040CE00(Moby *, vu0_q, vu0_q);
extern f32 func_L01_0063FFE0(Player *, s32, f32, f32, f32);

/* The object that stands for a player, -1 without one. */
static __inline__ s32 owner_of(s32 index) {
    if (index >= 0) {
        Player *player = D_003367B8[index];

        index = player ? player->owner : -1;
    } else {
        index = -1;
    }
    return index;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(v, v), weight, &saved[0]);

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *from, const vu0_q *to) {
    vu0_q origin = *from;

    return length(vu0_sub_xyz(*to, origin));
}

/* A flat vector of length 1 at an angle. */
static __inline__ vu0_q at_angle(f32 angle) {
    f32 sc[2];
    s32 vf15;

    vu0_q lanes;
    u64 zw = vu0_pair_const(0, 0);

    lanes = vu0_call_c60(angle, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_pack(vu0_pair_floats(sc[1], sc[0]), zw);
}

/* The hit level of a burst. */
static __inline__ u8 burst_level(void) {
    return 1;
}

/* Counts a hit or a miss of a weapon for one of the first two players. */
static __inline__ void count_hit(s32 index, s32 weapon) {
    if (index < 2) {
        hero_stats[index].hits[weapon]++;
    }
}

static __inline__ void count_miss(s32 index, s32 weapon) {
    if (index < 2) {
        hero_stats[index].misses[weapon]++;
    }
}

/* Bursts a shot of the fourth weapon: what its owner's upgrade adds to the burst, then the damage to everything within
 * its range except the moby that was hit directly. The first load of the push reads it before it is set, as on
 * the disc: its z and w are written one by one afterwards. */
void func_L01_0040F0D0(Moby *moby, vu0_q *up, Moby *direct_hit, s32 weak) {
    Vars *vars = moby->fAC;
    Player *player = vars->player;
    f32 range;
    f32 damage;
    vu0_q *at;
    s32 upgrades;
    s32 flags;
    s32 count;
    s32 i;

    weak = D_0021EE54 == 1 ? weak : 1;
    func_L01_0040CE00(moby, moby->fC0, *up);
    if (func_0054BD48(vars->player->inventory, 4) == 2) {
        s32 low_count = vars->f3C < 6;

        func_004222C8(moby, vars, -1, 4, 0);
        func_00429F80(moby, player, vars, 4, !low_count);
        vars->f50 = 0;
    }
    if (func_0054BD48(vars->player->inventory, 4) == 1) {
        vu0_q velocity = vu0_scale_xyz(vu0_scale_xyz(vars->direction, vu0_load_x(vars->speed)), vu0_const_x(0x3DCCCCCD));
        s32 level = func_005492C0(vars->player->inventory, 4);
        f32 size;

        if (level < 10) {
            size = (level + 1) * 3.0f;
        } else {
            size = (level - 9) * 0.333333f + 30.0f;
        }
        if (D_0021EE54 == 1) {
            size = 10.0f;
        }
        func_0041FC28(moby->f10, velocity, vars->f80, vars->player, game_frame_count, size, 4);
    }
    if (func_0054BD48(vars->player->inventory, 4) == 4) {
        Entry entry = *func_L00_00705200(4);
        s32 level = func_005492C0(vars->player->inventory, 4);
        f32 speed;

        if (level < 10) {
            speed = entry.f2C * (level + 1);
        } else {
            speed = entry.f2C * 10.0f + (level - 9) * entry.f2C * 0.111111f;
        }
        func_0042BE18(moby, entry.f28, 0, 0x800, entry.f26 - (entry.f26 >> 2), entry.f26 + (entry.f26 >> 2), 4, 0.20000002f, speed);
    }
    range = 5.0f;
    upgrades = alpha_mod_installed_count(vars->player->inventory, 4, 5);
    if (upgrades > 0) {
        Level level = *func_L00_007051E8(5);

        range += level.f18 * upgrades;
    }
    at = &moby->f10;
    func_004EF038(owner_of(vars->player->index));
    flags = 0x80800;
    count = coll_test_sphere(at, range, 0x1000, moby, 0);
    func_004EF188();
    if (!weak) {
        flags = 0x80801;
    }
    if (func_0054BD48(vars->player->inventory, 4) == 3) {
        flags |= 0x800000;
    }
    if (func_0054BD48(vars->player->inventory, 4) == 7) {
        flags |= 0x80;
    }
    if (func_0054BD48(vars->player->inventory, 4) == 8) {
        flags |= 0x40;
    }
    if (func_0054BD48(vars->player->inventory, 4) == 6) {
        flags |= 0x100;
    }
    if (func_0054BD48(vars->player->inventory, 4) == 5) {
        flags |= 0x400;
    }
    damage = func_005499E0(vars->player->inventory, 4, 1, vars->player->f2FB0);
    for (i = 0; i < count; i++) {
        if (sphere_hit_mobys[i] != direct_hit && sphere_hit_mobys[i] != vars->f50) {
            Damage hit;
            vu0_q way;

            hit.source = moby;
            hit.flags = flags;
            hit.amount = D_0021EE54 == 1 || vars->player == 0 ? func_L01_0063FFE0(player, 4, 5.0f, distance(&moby->f10, &sphere_hit_mobys[i]->f10), 0.0f) : damage;
            hit.f20 = flags;
            hit.f18 = 3;
            hit.f19 = burst_level();

            if (D_0021EE54 == 1) {
                hit.f19 = 3;
            }
            hit.f1A = moby->fBC;
            hit.f28 = vars->fA4;
            way = at_angle(func_00454208(vec_x(sphere_hit_mobys[i]->f10) - vec_x(moby->f10), vec_y(sphere_hit_mobys[i]->f10) - vec_y(moby->f10)));
            *(vu0_q *)hit.f0 = vu0_set_xyz(*(vu0_q *)hit.f0, way);
            hit.f0[2] = 1.0f;
            hit.f0[3] = 5627.925f;
            if (hit.amount > 0.0f) {
                moby_damage_queue(sphere_hit_mobys[i], &hit);
            }
        }
    }
    if (D_0021EE54 != 1) {
        if (count) {
            count_hit(vars->player->index, 4);
        } else {
            count_miss(vars->player->index, 4);
        }
    }
}
