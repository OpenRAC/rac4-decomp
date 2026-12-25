/* cflags: -mvu0-use-vf0-vf5 @divpad -malign-jumps=2 -malign-loops=2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    struct Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
    s16 classId;
    u8 fBE;
} Moby;

typedef struct Vars {
    vu0_q velocity;
    vu0_q goal;
    s32 owner;
    s32 f24;
    s32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    u8 pad38[4];
    s32 sound;
    s16 f40;
    u8 f42;
} Vars;

typedef struct {
    u8 pad0000[0x2F14];
    s32 f2F14;
} Player;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    u8 pad2C[4];
} Query;

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
} Hit;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *moby;
} Sound;

extern Player *D_003367B8[];
extern Hit D_00239840;
extern vu0_q D_00239860;
extern u8 D_00222B9C[4];
f32 D_L05_00220D28 = 1.5f;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, Query *);
extern void func_00449A28(void *, void (*)(void *), void *);
extern s32 timer_tick_short(s16 *);
extern Sound *sound_from_handle(s16);
extern void func_0046C6B0(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void func_00474B88(Query *, Moby *, s32, vu0_q, f32);
extern void sound_stop_handle(s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern void func_L05_003EB7F0(void *);
extern void func_L05_003EBDF0(Moby *);

/* The team of a player, -1 for none. */
static __inline__ s32 team_of(s32 index) {
    if (index >= 0) {
        Player *player = D_003367B8[index];

        index = player ? player->f2F14 : -1;
    } else {
        index = -1;
    }
    return index;
}

/* Whether what was hit is itself a shot. */
static __inline__ s32 hit_shot(Hit *hit) {
    Moby *moby = hit->moby;
    s32 found = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->classId == 0x186D || moby->classId == 0x10A9)) {
        found = 1;
    }
    return (u8)found;
}

/* Moves a point on. */
static __inline__ void move_by(vu0_q *point, vu0_q step) {
    *point = vu0_add_xyz(*point, step);
}

/* Sets the point that lies a length ahead of an object. */
static __inline__ void set_ahead(vu0_q *to, Moby *moby, vu0_q way, f32 length) {
    vu0_q step = vu0_resize_copy(way, length);

    *to = vu0_add_xyz(moby->position, step);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* Whether a sound still plays for an object. */
static __inline__ s32 plays(s32 handle, Moby *moby) {
    s32 on = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && moby == sound->moby) {
        on = sound->f10 != 0;
    }
    return on;
}

/* Stops the sound of an object when it still plays. */
static __inline__ void stop_sound(s32 *handle, Moby *moby) {
    Sound *sound = sound_from_handle(*handle);

    if (sound != 0 && moby == sound->moby && sound->f10 != 0) {
        sound_stop_handle(*handle);
        *handle = -1;
    }
}

/* Whether this is the first update of an object. */
static __inline__ s32 first_time(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Whether a point is outside the world. */
static __inline__ s32 outside(vu0_q p) {
    s32 r = 0;

    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f ||
        vec_z(p) < 2.0f || vec_z(p) > 1021.0f) {
        r = 1;
    }
    return (u8)r;
}

/* Tests the way of a shot, and sets off another shot that it meets. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, Moby *parent, Query *query, s32 owner) {
    s32 hit;

    func_004EF038(team_of(owner));
    hit = coll_test_line(from, to, 0x1000, parent, query);
    if (hit) {
        if (hit_shot(&D_00239840)) {
            Moby *other = D_00239840.moby;

            if ((u8)(other->state ^ 3) == 0) {
                func_00474368(other, 4, -1);
            }
        }
    }
    func_004EF188();
    return hit;
}

/* Updates a shot: moves it, tests the way before it for a hit, and sets the time it takes to the point it hits. It goes
 * when that time is over or when it leaves the world. */
void func_L05_003EB1D0(Moby *moby) {
    Vars *vars = moby->vars;

    if (moby->state == 1) {
        if (first_time(moby)) {
            if (!plays(vars->sound, moby)) {
                vars->sound = func_004E2EF0(1, 4, moby);
            }
        } else {
            move_by(&moby->position, vars->velocity);
        }
        if (timer_tick_short(&vars->f40) && vars->f42) {
            stop_sound(&vars->sound, moby);
            func_0046C6B0(moby);
            return;
        }
        if (!vars->f42) {
            if (vars->f30 < vars->f34) {
                vars->f30 = fmin_asm(vars->f30 + length_of(vars->velocity), vars->f34);
            }
            {
                Query query;
                vu0_q end, step;
                s32 inside;

                inside = vars->f30 < length_of(vars->velocity);
                if ((u8)inside) {
                    end = vu0_add_xyz(moby->position, vars->velocity);
                } else {
                    end = vu0_resize_at(&vars->velocity, vars->f30);
                    end = vu0_add_xyz(end, moby->position);
                }
                step = vu0_resize_at(&vars->velocity, D_L05_00220D28);
                func_00474B88(&query, moby, vars->f28, step, vars->f2C);
                query.f28 = vars->f24;
                if (vars->f40 == 0) {
                    set_ahead(&D_00239860, moby, vars->velocity, vars->f30);
                }
                if (vars->f40 == 0 || trace(&moby->position, &end, moby->parent, &query, vars->owner)) {
                    vars->f42 = 1;
                    vars->goal = D_00239860;
                    vars->f40 = ((s32)(length_of(vu0_sub_xyz(moby->position, vars->goal)) / length_of(vars->velocity)) * 5 + 2) / 6;
                    func_L05_003EBDF0(moby);
                }
            }
        }
        func_00449A28(D_00222B9C, func_L05_003EB7F0, moby);
    }
    if (outside(moby->position)) {
        stop_sound(&vars->sound, moby);
        func_0046C6B0(moby);
    }
}
