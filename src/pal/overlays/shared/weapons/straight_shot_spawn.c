/* cflags: @stackargs @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 group;
    u8 pad4[0x26E0];
    s32 weapon;
} Player;

typedef struct {
    vu0_q direction;
    u8 pad10[0x10];
    f32 random;
    f32 damage;
    s32 flags;
    s32 f2C;
    Player *player;
    u8 pad34;
    u8 predict_timer;
    u8 f36;
    u8 pad37;
    u8 state;
    u8 f39;
    u8 f3A;
    u8 level;
    f32 speed;
    u8 pad40[0xC];
    s32 spawn_frame;
    u8 pad50[0x10];
    vu0_q start;
    vu0_q last;
    s32 f80;
    u8 pad84[0x18];
    s32 alpha;
} StraightShotVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 f23;
    u8 pad24[0xC];
    u8 alpha;
    u8 pad31;
    s16 range;
    u16 flags;
    u8 pad36[0x5A];
    s32 f90;
    u8 pad94[4];
    s32 collision;
    u8 pad9C[0x10];
    StraightShotVars *vars;
    u8 padB0[8];
    struct Moby *owner;
} Moby;

extern struct { s32 v; } game_frame_count;
extern Moby *moby_spawn_pal(s32, s32);
extern f32 rand_angle_pal(void);
extern void func_00474368(void *, s32, s32);
extern s32 color_cycle_get(s32);
extern void sound_stop_moby_voices(void *, s32);
extern s32 weapon_get_level_pal(s32, s32);
extern void shot_predict_impact(Moby *);
extern vu0_q straight_shot_pick_direction(Moby *, vu0_q);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    v = vu0_mul(v, v);
    v = vu0_sum_acc(v, vu0_ones(), acc);
    return vu0_sqrt_into(v, saved, v);
}

Moby *straight_shot_spawn(Moby *owner, Player *player, vu0_q *position, const vu0_q *velocity, f32 damage, s32 flags, s32 f39, u8 f3A, s32 start, s32 level) STACK_ARGS;

/* Fires a shot along a velocity for an owner; a player's shot takes its level from the weapon it holds. */
Moby *straight_shot_spawn(Moby *owner, Player *player, vu0_q *position, const vu0_q *velocity, f32 damage, s32 flags, s32 f39, u8 f3A, s32 start, s32 level) {
    Moby *moby = moby_spawn_pal(0x1095, 0xA0);
    StraightShotVars *vars;

    if (moby == 0) {
        return 0;
    }
    moby->owner = owner;
    moby->range = 0xFF;
    moby->alpha = 0xFF;
    moby->state = 0;
    moby->position = *position;
    vars = moby->vars;
    moby->f23 = 0x80;
    vars->direction = unit_of(*velocity);
    vu0_store_x(&vars->speed, length(*velocity));
    vars->flags = flags;
    vars->random = rand_angle_pal();
    vars->damage = damage;
    vars->state = 0;
    vars->f2C = 0;
    vars->player = player;
    vars->start = *position;
    vars->f80 = 0x23;
    vars->predict_timer = 0;
    vars->last = *position;
    vars->f39 = f39;
    vars->f36 = 0x11;
    vars->f3A = f3A;
    vars->level = level;
    vars->spawn_frame = game_frame_count.v;
    moby->collision = 0;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    sound_stop_moby_voices(moby, 1);
    if (vars->level == 0 && player != 0) {
        s32 weapon_value;

        moby->f90 = player->group;
        weapon_value = weapon_get_level_pal(vars->player->weapon, 2);
        if (weapon_value >= 9) {
            vars->level = 1;
            vars->f80 = 0x69;
        }
        if (weapon_value == 0x62) {
            vars->alpha = color_cycle_get(0x7F);
        }
    }
    if (vars->level >= 2) {
        vars->f80 = 0x69;
        vars->direction = straight_shot_pick_direction(moby, vars->direction);
    }
    vars->pad34 = (vars->f80 * 5 + 2) / 6 + 0xA;
    shot_predict_impact(moby);
    if (start != 0) {
        func_00474368(moby, 1, -1);
    }
    return moby;
}
