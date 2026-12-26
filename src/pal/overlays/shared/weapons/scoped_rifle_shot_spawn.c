/* cflags: @stackargs @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "stack_args.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 id;
    u8 pad4[0x266D - 4];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    s32 weapons;
} Player;

typedef struct Moby Moby;

typedef struct {
    vu0_q way;
    vu0_q start;
    vu0_q target;
    vu0_q up;
    u8 seen;
    u8 power;
    s16 life;
    s16 life_left;
    u8 pad46[2];
    u8 mode;
    u8 sound;
    s32 f4C;
    u8 pad50[0x60 - 0x50];
    f32 scale;
    Player *player;
    s32 kind;
    Moby *owner;
} RifleShotVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x30 - 0x20];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 flags;
    u8 pad36[0x90 - 0x36];
    s32 player_id;
    u8 pad94[4];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    RifleShotVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
};

extern Moby *moby_spawn_pal(s32, s32);
extern f32 weapon_get_shot_speed(s32);
extern void sound_stop_moby_voices(Moby *, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 scoped_rifle_shot_advance_and_hit(Moby *, vu0_q *);
extern void scoped_rifle_shot_queue_draw(Moby *);
extern s32 weapon_get_level_pal(s32, s32);

Moby *scoped_rifle_shot_spawn(vu0_q start, vu0_q target, vu0_q way, vu0_q up, Player *player, s32 kind, Moby *owner, s32 seen, s32 mode, u8 sound) STACK_ARGS;

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Fills the other two rows of a matrix from its first one and a direction upwards. */
static __inline__ void fill_rows(vu0_q *m, const vu0_q *up) {
    m[1] = cross(m[0], *up);
    m[2] = cross(m[1], m[0]);
}

/* Writes a vector scaled to length 1. */
static __inline__ void put_unit(vu0_q *out, vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    *out = r;
}

/* Fires a shot from start to target along way: makes its moby, turns it to where it flies, and sets how long it lives and
 * how strong it is for the player's weapon. A shot that hits something where it starts goes off at once. */
Moby *scoped_rifle_shot_spawn(vu0_q start, vu0_q target, vu0_q way, vu0_q up, Player *player, s32 kind, Moby *owner, s32 seen, s32 mode, u8 sound) {
    Moby *moby = moby_spawn_pal(0x1097, 0x1F0);
    RifleShotVars *vars;
    s32 level;
    s32 life;

    if (moby == 0) {
        return 0;
    }
    vars = moby->vars;
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    moby->f31 = 1;
    moby->flags |= 0x100;
    moby->pos = start;
    vars->target = target;
    vars->start = start;
    vars->way = way;
    vars->up = unit_of(up);
    put_unit(&moby->basis[0], way);
    fill_rows(moby->basis, &vars->up);
    life = 207.0f / weapon_get_shot_speed(5);
    vars->life = (life * 5 + 2) / 6;
    vars->life_left = vars->life - 5;
    vars->mode = mode;
    vars->sound = sound;
    vars->scale = 1.0f;
    vars->kind = kind;
    vars->owner = owner;
    vars->seen = seen;
    vars->player = player;
    vars->f4C = 0;
    moby->player_id = player->id;
    moby->collision = 0;
    moby->flags = (moby->flags | 0x41) & ~0x1000;
    sound_stop_moby_voices(moby, 1);
    func_00474368(moby, 0, -1);
    if (mode == 1 || (player != 0 && player->is_local)) {
        vu0_q from = start;

        moby->pos = vu0_add_xyz(start, way);
        if (scoped_rifle_shot_advance_and_hit(moby, &from) != 0) {
            func_00474368(moby, 1, -1);
        }
        scoped_rifle_shot_queue_draw(moby);
    }
    level = weapon_get_level_pal(vars->player->weapons, 5);
    if (level >= 0x62) {
        vars->power = 2;
    } else if (level >= 9) {
        vars->power = 1;
    }
    return moby;
}
