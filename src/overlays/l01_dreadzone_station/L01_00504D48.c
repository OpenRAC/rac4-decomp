/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x85];
    u8 f85;
    u8 pad86[0x280 - 0x86];
    f32 health;
    s32 full;
    u8 f288;
    u8 f289;
    u8 f28A;
    u8 pad28B[0x310 - 0x28B];
    vu0_q aim;         /* where its target is */
    Moby *target;
    u8 pad324[0x520 - 0x324];
    Moby *beam;
    s32 sound;
    s32 stuck;         /* frames in which it could not move */
    s32 phase;
    vu0_q goal;        /* a place beside its target, x 0 for none */
    s32 area[2];
    s32 leaving;
    u8 pad54C[4];
    s32 places[4];
    vu0_q place;       /* the place it goes to */
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 flags;
    u8 pad36[2];
    u64 color;
    u8 pad40[8];
    f32 f48;
    u8 pad4C[8];
    u8 anim;
    u8 f55;
    u8 pad56[0x11];
    u8 f67;
    u8 pad68;
    u8 f69;
    u16 age;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[8];
    Moby *owner;
    u8 padBC[2];
    u8 entered;
    u8 padBF;
    vu0_q basis[3];
    f32 turn[4];
};

typedef struct {
    u8 pad0[0x2E20];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *moby;
} Player;

typedef struct {
    u8 pad0[0xD78];
    Player *player;
    s32 power;
} BeamVars;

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
} Shake;

typedef struct {
    u8 pad0[0x10];
    u8 active;
    u8 pad11[0x1C - 0x11];
    Moby *moby;
} Sound;

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x40];
} Cuboid;

extern void func_L01_00506568(Moby *);
extern s32 func_L01_00506848(Moby *);
extern void func_004E1A58(Moby *, s32);
extern void func_L00_006295A0(s32, s32, s32);
extern void func_L00_00658440(s32);
extern void func_00473A88(Moby *, s32, s32);
extern void func_00473868(Moby *, s32, s32, f32);
extern void func_0046BDD0(Moby *);
extern s32 func_L00_005EE1D8(Moby *, f32);
extern void func_00480EC8(Moby *, vu0_q, f32);
extern s32 func_L01_005AB390(Moby *, vu0_q);
extern s32 func_L01_0064E8F0(void *);
extern f32 func_004757A0(f32 *, f32, f32);
extern s32 func_L01_005B4FE8(Moby *, s32, s32);
extern f32 func_0046C060(Moby *);
extern s32 func_L01_00592EB8(Moby *, s32, f32, f32, s32, f32, s32, s32, s32);
extern s32 func_L01_005AB2A0(Moby *, vu0_q, f32, vu0_q);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern void func_0046C880(Moby *, s32, vu0_q *);
extern f32 func_00472630(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472560(s32);
extern Moby *func_L01_00504A48(Moby *, vu0_q, vu0_q, Moby *, s32, s32);
extern Moby *func_0046B930(s32, s32);
extern void func_00472798(vu0_q *, f32, f32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_00506CC8(Moby *, s32);
extern void func_004DFF28(s32 *, Moby *, s32);
extern Sound *func_00453EB0(s16);
extern void func_004E1AE8(s32);
extern void func_L01_00506C30(Moby *, s32);
extern void func_L01_00506C78(Moby *);
extern s32 D_0021DDB4;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 D_00223DA0;
extern Cuboid *D_00222DA0[1];
extern u8 (*D_00222D14)[0x100];
extern Player *D_003660F8[];
extern Shake D_00230280[];
extern u8 *D_00298958[];
f32 D_00222700 = 3.5f;
extern f32 D_00222704;

/* The length of v on the ground. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* A flat vector at an angle around z. */
static __inline__ vu0_q flat_direction(f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0));
}

/* Row 2 of a joint: where it points. */
static __inline__ vu0_q joint_way(Moby *moby, s32 joint) {
    vu0_q rows[4];

    func_0046C880(moby, joint, rows);
    return rows[2];
}

/* How far the beam starts in front of the mouth. */
static __inline__ vu0_q beam_reach(Moby *moby) {
    vu0_q rows[4];

    func_0046C880(moby, 9, rows);
    return vu0_resize_copy(rows[2], 3.0f);
}

/* Copies the place of a moby. */
static __inline__ void copy_place(vu0_q *place, const Moby *moby) {
    *place = moby->position;
}

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 enter_state(Moby *moby) {
    s32 fresh = (moby->entered ^ 1) & 1;

    if (fresh != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Starts an animation unless it runs already. */
static __inline__ void play(Moby *moby, s32 anim, s32 blend, f32 start) {
    if (moby->anim != anim) {
        func_00473868(moby, anim, blend, start);
    }
}

/* Removes the beam. */
static __inline__ void remove_beam(Vars *vars) {
    if (vars->beam != 0) {
        func_0046BDD0(vars->beam);
        vars->beam = 0;
    }
}

/* Ends the sound of the beam. */
static __inline__ void stop_sound(Moby *moby, Vars *vars) {
    Sound *sound = func_00453EB0(vars->sound);

    if (sound != 0 && moby == sound->moby && sound->active != 0) {
        func_004E1AE8(vars->sound);
        vars->sound = -1;
    }
}

/* Switches on one of its 32 parts and the others off. */
static __inline__ void use_part(Moby *moby, s32 part) {
    s32 i;

    for (i = 1; i < 0x21; i++) {
        func_L01_005B4FE8(moby, i, 0);
    }
    func_L01_005B4FE8(moby, part, 1);
}

/* Whether it is close to its target and has no place to go to yet. */
static __inline__ s32 needs_goal(Moby *moby, Vars *vars) {
    s32 r = 0;

    if (flat_length(vu0_sub_xyz(moby->position, vars->target->position)) < 12.0f && vu0_load_f(&((f32 *)&vars->goal)[0]) == 0.0f) {
        r = 1;
    }
    return (u8)r;
}

/* Whether it is at its goal or cannot get there. */
static __inline__ s32 arrived(Moby *moby, Vars *vars) {
    s32 r = 0;

    if (flat_length(vu0_sub_xyz(moby->position, vars->goal)) <= 1.0f || vars->stuck > 10) {
        r = 1;
    }
    return (u8)r;
}

/* Whether it stands still although it should walk. */
static __inline__ s32 is_stuck(Moby *moby, vu0_q before) {
    s32 r = 0;

    if (flat_length(vu0_sub_xyz(before, moby->position)) < 0.06666667f && moby->state == 2 && moby->age > 10) {
        r = 1;
    }
    return (u8)r;
}

/* Sets how a spark looks. */
static __inline__ void set_look(u8 *spark) {
    if (spark != 0) {
        spark[3] = 0x44;
        spark[2] = *D_00298958[0x35];
    }
}

/* Updates a large walking enemy: it walks to its target, strikes with its arms, fires missiles and a beam, and retreats
 * to a place far from its target between two phases. way is read before it is set, as on the disc (the lqc2 from sp+0xC0): only its
 * w is left. The search for the farthest place measures it again but never notes the length, so the last place that is
 * farther than the first one wins. */
void func_L01_00504D48(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q before;

    if (moby->state == 0) {
        func_L01_00506568(moby);
    }
    if (func_L01_00506848(moby) != 0) {
        return;
    }
    if (D_0021DDB4 == 2) {
        moby->f98 = 0;
        moby->flags |= 0x41;
        moby->flags &= ~0x1000;
        func_004E1A58(moby, 1);
        return;
    }
    moby->flags |= 0x1000;
    moby->flags &= ~0x41;
    before = moby->position;
    switch (moby->f69) {
    case 0:
        if (vars->target != 0) {
            func_L00_006295A0(0, 0x400, 1);
            func_L00_00658440(0x75AE);
            func_00473A88(moby, 2, 1);
        }
        break;
    case 1:
        if (vars->target == 0 && moby->state != 0x12 && vars->leaving == 0) {
            func_00473A88(moby, 0x12, -1);
            play(moby, 3, 10, 0.0f);
            remove_beam(vars);
        }
        break;
    case 2:
        break;
    }
    switch (moby->state) {
    case 1:
        vars->f85 = 2;
        break;
    case 18:
        vars->f85 = 2;
        if (vars->target != 0) {
            func_00473A88(moby, 2, 1);
        }
        if (D_003660F8[0]->health <= 0.0f && moby->f67 == 0) {
            f32 left = vars->health / vars->full;

            if (D_0021E824 == 0 && D_0021E828 == 1 && D_003660F8[1]->health <= 0.0f) {
                remove_beam(vars);
                if (left < 0.95f) {
                    D_00223DA0++;
                }
                moby->f67 = 1;
            } else if (D_0021E824 != 0 || D_0021E828 != 1) {
                remove_beam(vars);
                if (left < 0.95f) {
                    D_00223DA0++;
                }
                moby->f67 = 1;
            }
        }
        break;
    case 4:
        vars->f85 = 2;
        if (func_L00_005EE1D8(moby, 17.0f)) {
            play(moby, 0x1A, 5, 0.0f);
            func_00473A88(moby, 5, -1);
        }
        break;
    case 5:
        vars->f85 = 2;
        if (enter_state(moby)) {
            Cuboid *spot;
            f32 best;
            s32 i;

            vars->leaving = 1;
            spot = &D_00222DA0[0][vars->places[0]];
            vars->place = spot->position;
            best = flat_length(vu0_sub_xyz(vars->aim, spot->position));
            for (i = 1; i < 4; i++) {
                spot = &D_00222DA0[0][vars->places[i]];
                if (flat_length(vu0_sub_xyz(vars->aim, spot->position)) > best) {
                    vars->place = spot->position;
                    flat_length(vu0_sub_xyz(vars->aim, spot->position));
                }
            }
        }
        if (flat_length(vu0_sub_xyz(moby->position, vars->place)) > 1.5f) {
            func_00480EC8(moby, vars->place, 0.15f);
        } else if (vars->target != 0) {
            func_L01_005AB390(moby, vars->aim);
        }
        if (func_L01_0064E8F0(D_00222D14[vars->phase == 1 ? vars->area[0] : vars->area[1]]) || moby->age > 400) {
            vars->leaving = 0;
            func_00473A88(moby, 6, -1);
            play(moby, 0x1F, 6, 0.0f);
            moby->f55 |= 0x10;
        }
        break;
    case 6:
        vars->f85 = 2;
        func_004757A0(&D_00222700, 3.5f, 0.26666668f);
        if (func_L00_005EE1D8(moby, 9.0f)) {
            func_00473A88(moby, 2, -1);
        }
        break;
    case 7:
        vars->f85 = 2;
        func_004757A0(&D_00222700, 3.5f, 0.26666668f);
        if (func_L00_005EE1D8(moby, 9.0f)) {
            func_00473A88(moby, 12, -1);
            play(moby, 3, 10, 0.0f);
        }
        break;
    case 2:
        if (enter_state(moby)) {
            vars->goal = vu0_set_x(vars->goal, vu0_const_x(0));
        }
        use_part(moby, 2);
        if (needs_goal(moby, vars)) {
            vars->goal = vu0_resize_copy(moby->basis[0], 5.0f);
            vars->goal = vu0_add_xyz(vars->goal, vars->target->position);
        }
        func_0046C060(moby);
        if (vec_x(vars->goal) != 0.0f) {
            func_00480EC8(moby, vars->goal, 0.15f);
        } else {
            func_00480EC8(moby, vars->aim, 0.15f);
        }
        if (arrived(moby, vars)) {
            vars->f85 = 2;
            func_00473A88(moby, 3, -1);
            moby->f48 = 1.0f;
        }
        func_L01_00592EB8(moby, 0, 0.75f, vars->f288, 1, 1.0f, 0, 1, 0);
        func_L01_00592EB8(moby, 1, 0.75f, vars->f288, 1, 1.0f, 0, 1, 0);
        func_L01_00592EB8(moby, 2, 0.75f, vars->f288, 1, 1.0f, 0, 1, 0);
        func_L01_00592EB8(moby, 3, 0.75f, vars->f288, 1, 1.0f, 0, 1, 0);
        break;
    case 3:
        if (enter_state(moby)) {
            vars->goal = vu0_set_x(vars->goal, vu0_const_x(0));
        }
        use_part(moby, 3);
        func_0046C060(moby);
        func_00480EC8(moby, vars->aim, 0.15f);
        if (flat_length(vu0_sub_xyz(moby->position, vars->aim)) < 6.0f) {
            vars->f85 = 2;
            moby->f55 &= 0x10;
            func_00473A88(moby, 9, -1);
            play(moby, 4, 15, 0.0f);
            moby->f48 = 1.0f;
        }
        func_L01_00592EB8(moby, 0, 0.75f, vars->f288, 1, 1.0f, 0, 1, 0);
        func_L01_00592EB8(moby, 1, 0.75f, vars->f288, 1, 1.0f, 0, 1, 0);
        func_L01_00592EB8(moby, 2, 0.75f, vars->f288, 1, 1.0f, 0, 1, 0);
        func_L01_00592EB8(moby, 3, 0.75f, vars->f288, 1, 1.0f, 0, 1, 0);
        break;
    case 11:
        func_L01_005AB2A0(moby, vu0_add_xyz(vu0_resize_copy(moby->basis[1], -4.0f), moby->position), 0.13333334f, vars->aim);
        if (moby->f55 & 2) {
            func_00473A88(moby, 14, -1);
            play(moby, 0x1B, 6, 0.0f);
            vars->f85 = 2;
        }
        if (func_L00_005EE1D8(moby, 3.0f) || func_L00_005EE1D8(moby, 8.0f) || func_L00_005EE1D8(moby, 14.0f) ||
            func_L00_005EE1D8(moby, 19.0f)) {
            vu0_q muzzle, way;
            f32 facing;
            s32 i;

            for (i = 0; i < 2; i++) {
                func_0046C978(moby, 7, &muzzle);
                facing = moby->turn[2];
                way = vu0_set_xyz(way, flat_direction(func_00453B10(facing, func_00472630(15.0f, 35.0f) * 0.017453292f)));
                way = vu0_set_z(way, vu0_float_x(func_004725D8(0.0f, 25.0f) * 0.017453292f));
                way = vu0_resize_at(&way, 0.6666667f);
                func_L01_00504A48(moby, muzzle, way, vars->target, func_00472560(3), vars->f289);
                func_0046C978(moby, 8, &muzzle);
                facing = moby->turn[2];
                way = vu0_set_xyz(way, flat_direction(func_00453B10(facing, func_00472630(15.0f, 35.0f) * 0.017453292f)));
                way = vu0_set_z(way, vu0_float_x(func_004725D8(0.0f, 25.0f) * 0.017453292f));
                way = vu0_resize_at(&way, 0.6666667f);
                func_L01_00504A48(moby, muzzle, way, vars->target, func_00472560(3), vars->f289);
            }
        }
        break;
    case 12:
        vars->f85 = 2;
        play(moby, 3, 10, 0.0f);
        if (moby->f55 & 2) {
            moby->f55 &= ~0x10;
            func_00473A88(moby, 2, -1);
        }
        break;
    case 13:
        vars->f85 = 2;
        func_L01_005AB390(moby, vars->aim);
        if (moby->age > 60) {
            func_00473A88(moby, 14, -1);
            play(moby, 0x1B, 6, 0.0f);
        }
        break;
    case 14:
        vars->f85 = 2;
        func_L01_005AB390(moby, vars->aim);
        func_004757A0(&D_00222700, D_00222704, 0.26666668f);
        if (moby->age > 60) {
            vu0_q point;
            vu0_q reach;
            BeamVars *data;
            Moby *beam;
            Player *player;
            s32 i, j;

            func_00473A88(moby, 15, -1);
            play(moby, 0x1C, 6, 0.0f);
            beam = func_0046B930(0x1AF1, 0xD80);
            func_0046C978(moby, 9, &point);
            reach = vu0_resize_copy(joint_way(moby, 9), 2.0f);
            point = vu0_add_xyz(point, reach);
            beam->f30 = 0xFF;
            beam->f32 = 0xFF;
            beam->f31 = 1;
            beam->owner = moby;
            beam->position = point;
            *(vu0_q *)beam->turn = *(vu0_q *)moby->turn;
            beam->color = moby->color;
            beam->position = vu0_add_xyz(vu0_resize_copy(moby->basis[2], 3.0f), beam->position);
            data = (BeamVars *)beam->vars;
            for (j = 0, player = D_003660F8[0]; j < 10; j++, player = D_003660F8[j]) {
                if (player != 0 && player->moby == vars->target) {
                    break;
                }
            }
            data->player = player;
            D_00230280[0].f40 = 0.1f;
            D_00230280[0].f48 = 0x5A;
            D_00230280[0].f20 = 0.2f;
            D_00230280[0].f28 = 0x3C;
            D_00230280[0].f2C = 0;
            data->power = vars->f28A;
            vars->beam = beam;
            for (i = 0; i < 300; i++) {
                vu0_q start, velocity;
                s32 life;
                f32 size;

                copy_place(&start, moby);
                func_00472798(&velocity, 0.5f, 0.5833334f);
                life = func_00472630(2.0f, 3.0f);
                size = func_004725D8(0.8f, 1.25f) * 210000.0f;
                set_look(func_L00_00617B48(&start, &velocity, 0x3C, 0, life, 0x7F, 0x7F, 6, size, 2100.0f, 0.0f));
                life = func_00472630(2.0f, 3.0f);
                size = func_004725D8(0.8f, 1.25f) * 210000.0f;
                set_look(func_L00_00617B48(&start, &velocity, 0x3C, 0x307C30, life, 0x30, 0x30, 0, size * 1.25f, 4200.0f, 0.0f));
            }
        }
        break;
    case 15: {
        vu0_q point;
        vu0_q reach;

        vars->f85 = 2;
        func_L01_005AB390(moby, vars->aim);
        func_0046C978(moby, 9, &point);
        reach = beam_reach(moby);
        point = vu0_add_xyz(point, reach);
        point = vu0_sub_z(point, vu0_const_x(0x40000000));
        vars->beam->position = point;
        *(vu0_q *)vars->beam->turn = *(vu0_q *)moby->turn;
        if (moby->age > 240) {
            func_0046BDD0(vars->beam);
            vars->beam = 0;
            func_00473A88(moby, 7, -1);
            play(moby, 0x1F, 6, 0.0f);
            moby->f55 |= 0x10;
        }
        break;
    }
    case 8:
        func_L01_005AB390(moby, vars->aim);
        vars->f85 = 2;
        if (moby->f55 & 2) {
            moby->f55 &= 0x10;
            func_00473A88(moby, 9, -1);
            play(moby, 4, 10, 4.0f);
        }
        func_L01_00592EB8(moby, 4, 1.4f, vars->f288, 1, 1.0f, 0, 1, 0);
        func_L01_00592EB8(moby, 5, 0.75f, vars->f288, 1, 1.0f, 0, 1, 0);
        func_L01_00592EB8(moby, 6, 0.75f, vars->f288, 1, 1.0f, 0, 1, 0);
        break;
    case 9:
        vars->f85 = 2;
        if (moby->f55 & 2) {
            moby->f55 |= 0x10;
            if (vars->phase == 1 || vars->phase == 2) {
                func_00473A88(moby, 11, -1);
            } else if (vars->phase == 0) {
                func_00473A88(moby, 14, -1);
                play(moby, 0x1B, 6, 0.0f);
                vars->f85 = 2;
            }
        }
        func_L01_00592EB8(moby, 0, 0.5f, vars->f288, 1, 1.0f, 0, 1, 0);
        func_L01_00592EB8(moby, 2, 0.5f, vars->f288, 1, 1.0f, 0, 1, 0);
        break;
    case 16:
        if (enter_state(moby)) {
            func_L01_00506CC8(moby, 0);
            func_0046BDD0(moby);
            return;
        }
        break;
    }
    if (vars->beam != 0) {
        func_004DFF28(&vars->sound, moby, 0x12);
    } else {
        stop_sound(moby, vars);
    }
    func_L01_00506C30(moby, 1);
    func_L01_00506C78(moby);
    if (is_stuck(moby, before)) {
        vars->stuck++;
    } else if (moby->state == 2 && moby->age > 10) {
        vars->stuck--;
    }
    if (vars->stuck < 0) {
        vars->stuck = 0;
    }
}
