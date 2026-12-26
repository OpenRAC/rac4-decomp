/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
    u8 pad26E8[0x828];
    s32 player;
    s32 team;
    u8 pad2F18[0x98];
    f32 damage_multiplier;
} Hero;

typedef struct Moby Moby;

typedef struct {
    Hero *hero;
    u8 count;
    u8 pad5[0x1B];
    Moby *targets[8];
    vu0_q goal;
    vu0_q eye;
    vu0_q path;
} Vars;

struct Moby {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xC];
    s16 cls;
    u8 flags;
};

typedef struct {
    u8 pad0[0x10];
    vu0_q aim;
    vu0_q speed;
    u8 pad30[0x20];
    vu0_q eye;
    vu0_q turn;
} Beam;

typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    u16 class_id;
    u8 pad1C[0x14];
} LockBeamDamageRecord;

extern struct { vu0_q *points; } D_00222B1C;
extern s32 game_frame_count;
extern Hero *hero_pointers[];
extern Moby *sphere_hit_mobys[];
extern u8 beam_ribbon_params[];
extern Moby *beam_weapon_get_target(Moby *, s32);
extern vu0_q beam_weapon_get_aim_point(Moby *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern s32 ribbon_build_path(vu0_q *, vu0_q *, s32, void *);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern void damage_record_init(void *, void *, s32, vu0_q, f32);
extern void beam_weapon_add_target_on_line(Moby *, vu0_q, vu0_q, LockBeamDamageRecord *, Moby **, s32 *);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern void player_mobys_clear_collision(void);
extern s32 beam_weapon_is_target_excluded(Moby *, Moby **, s32);
extern void beam_weapon_append_target(Moby *, Moby *, s32);
extern void beam_weapon_damage_targets(Moby **, s32, LockBeamDamageRecord *);

/* The scalar product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q *saved) {
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* 1 for an even number. */
static __inline__ s32 is_even(s32 value) {
    return !(value & 1);
}

/* The owner id of a player, or -1. */
static __inline__ s32 owner_of(s32 player) {
    if (player >= 0 && hero_pointers[player] != 0) {
        player = hero_pointers[player]->team;
    } else {
        player = -1;
    }
    return player;
}

/* 1 the first time it is asked for an object. */
static __inline__ s32 first_time(Moby *moby) {
    if (is_even(moby->flags)) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* Collects the targets of a lock-on beam: every second piece of its curved path is searched, half of those in each frame,
 * then the place around its end. All of them take the damage record, and the end follows the first target. The flag of the
 * turn is kept a second time as 64 bits, as on the disc. */
void beam_weapon_collect_targets(Moby *moby, Beam *beam, vu0_q aim) {
    Vars *vars = moby->vars;
    vu0_q saved[1];
    LockBeamDamageRecord record;
    Moby *hits[12];
    vu0_q kept[2];
    s32 count;
    s32 points;
    s32 even;
    s32 i, k, n, c;
    vu0_q was;
    f32 damage;
    vu0_q *path;
    vu0_q point;

    beam->aim = aim;
    point = beam_weapon_get_aim_point(beam_weapon_get_target(moby, 0));
    if (dot(point, point, saved) > 0.0f) {
        vars->goal = point;
    }
    was = beam->eye;
    vars->eye = was;
    beam->eye = vector_lerp(vars->goal, was, 0.15f);
    path = D_00222B1C.points;
    points = ribbon_build_path(path, &vars->path, 2, beam_ribbon_params);
    damage = weapon_get_level_value(vars->hero->inventory, 2, 0, vars->hero->damage_multiplier);
    damage_record_init(&record, moby, 0x801, 0, damage);
    record.b19 = 1;
    record.class_id = moby->cls;
    record.b18 = 0;
    even = is_even(game_frame_count);
    count = 0;
    k = 0;
    for (i = 0; i < points - 1; i++) {
        s64 held;
        s32 turn;

        if (!is_even(i)) {
            continue;
        }
        k++;
        turn = is_even(k);
        held = turn;
        if ((held && even) || (!turn && !even)) {
            continue;
        }
        beam_weapon_add_target_on_line(moby, path[i], path[i + 2], &record, hits, &count);
    }
    player_mobys_restore_collision_except(owner_of(vars->hero->player));
    n = coll_test_sphere(&beam->eye, 0x85, 0, 0, 1.0f);
    player_mobys_clear_collision();
    for (i = 0; i < n; i++) {
        Moby *target = sphere_hit_mobys[i];

        if (beam_weapon_is_target_excluded(target, vars->targets, vars->count) == 0 && vars->count < 8) {
            beam_weapon_append_target(moby, target, target->cls);
        }
    }
    beam_weapon_damage_targets(vars->targets, vars->count, &record);
    {
        vu0_q step, end = vars->eye;

        step = vu0_sub_xyz(vars->goal, end);
        for (c = 1; c != -1; c--) {
        }
        kept[0] = beam->speed;
        kept[1] = beam->turn;
        if (first_time(moby)) {
            qzero_r(&beam->speed);
            qzero_r(&beam->turn);
        } else {
            beam->speed = vector_lerp(kept[0], vu0_scale_xyz(step, vu0_const_x(0x40E00000)), 0.3f);
            beam->turn = vector_lerp(kept[1], vu0_scale_xyz(step, vu0_const_x(0x41700000)), 0.3f);
        }
    }
}
