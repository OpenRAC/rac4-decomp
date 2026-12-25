/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/*
 * The partners who follow the player, updated once a frame:
 *
 * 1. every 16 frames, the mean place of what their eight slots hold;
 * 2. whether one of them is missing or takes no orders, which func_00496E78 is told;
 * 3. their centre and how far the farthest of them is from it, for `target_list_collect`;
 * 4. with the player in state 0x31 and none of the two at work, the nearest object of class 0x2077 that is ready;
 * 5. the eight orders: one that has lapsed is cleared, and each of the others goes to the partner nearest to it, or,
 *    for an order of kind 1, to all of them;
 * 6. where the first two of them go. That depends on what the player stands on and does: beside him, ahead of him to
 *    both sides when he moves, or back to their own places.
 *
 * All members are named by their offset. What they hold is known only as far as this function uses them.
 */

/* An object of the level: its place, its state and the class it was made from. */
typedef struct Obj {
    u8 pad0[0x10];
    vu0_q pos;          /* 0x10 */
    /* 0xFE and 0xFD: it is gone. */
    u8 state;           /* 0x20 */
    u8 pad21[7];
    /* The next one of the list that starts at D_L01_00222E34. */
    struct Obj *next;   /* 0x28 */
    u8 pad2C[0x69 - 0x2C];
    /* What a partner does: from 6 up he gets no orders. */
    u8 f69;             /* 0x69 */
    u8 pad6A[0xAC - 0x6A];
    u8 *vars;           /* 0xAC */
    u8 fB0;             /* 0xB0 */
    u8 padB1[0x0B];
    s16 cls;            /* 0xBC */
    /* Two of its axes. */
    vu0_q fC0;          /* 0xC0 */
    vu0_q fD0;          /* 0xD0 */
} Obj;

/* One of the eight orders a partner can be given. */
typedef struct {
    /* Its kind, an index into `squad_command_types`; 0 for none. */
    s32 f0;
    /* The object it is about. */
    Obj *f4;
    s32 f8;
    /* The frame it was given in. */
    s32 fC;
    /* Not 0 for an order that does not lapse and is not given out. */
    s32 f10;
    /* The cuboid it is about, or below 0. */
    s32 f14;
} SquadCommand;

/* What is known about a kind of order. */
typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA[2];
    s32 fC;             /* how many frames it lasts */
    u8 pad10[16];
} SquadCommandType;

/* The state of the partners. */
typedef struct {
    u8 f0;
    /* Whether f70 and f80 are set. */
    u8 f1;
    u8 pad2;
    /* Whether one of them can take orders. */
    u8 f3;
    /* The frame of the last update. */
    s32 f4;
    s32 f8;
    u8 padC[8];
    /* Two frames, kept from lying ahead of the present one. */
    s32 f14;
    s32 f18;
    /* How many slots of each of the two kinds are taken. */
    s32 f1C;
    s32 f20;
    u8 pad24[4];
    u8 f28[0x38];
    /* The mean place of what the slots hold. */
    vu0_q f60;
    /* A point and a direction to go by instead of the player's. */
    vu0_q f70;
    vu0_q f80;
    /* The player's speed, smoothed. */
    vu0_q f90;
    /* Where that speed takes the player. */
    vu0_q fA0;
    /* The places the first two return to. */
    vu0_q fB0;
    vu0_q fC0;
    u8 padD0[0x30];
    u8 f100[0xC0];
    /* The order each one follows. */
    SquadCommand *f1C0[4];
    /* The partners themselves. */
    Obj *f1D0[4];
    /* Bit 0: this one takes no orders. */
    s32 f1E0[4];
    /* How many updates in a row the player has stood on something that carries him. */
    s32 f1F0;
} Squad;

/* The player. */
typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;          /* 0xA0 */
    u8 padB0[0xA0];
    vu0_q vel;          /* 0x150 */
    u8 pad160[0x50];
    f32 f1B0;
    u8 pad1B4[4];
    f32 f1B8;
    u8 pad1BC[0x130];
    /* What he stands on, if it is an object. */
    Obj *ground;        /* 0x2EC */
    u8 pad2F0[0x25CC - 0x2F0];
    s32 state;          /* 0x25CC */
    s32 step;           /* 0x25D0 */
    s32 type;           /* 0x25D4 */
    u8 pad25D8[0x2EF0 - 0x25D8];
    /* The object that stands for him. */
    Obj *obj;           /* 0x2EF0 */
} Hero;

/* What func_0047C950 knows about an object of class 0x2077: ready with f8 at 5 and fA set. */
typedef struct {
    u8 pad0[8];
    s16 f8;
    u8 fA;
} Info;

/* A box placed in the level. */
typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

/* What func_00476ED0 knows about a partner; with bit 0x100 of f4 he is out of reach. */
typedef struct {
    u8 pad0[4];
    s32 f4;
} Path;

/* Two globals are read as the only member of a struct. */
typedef struct {
    s32 v;
} Frame;

typedef struct {
    Hero *p;
} HeroRef;

/* A truth value returned through memory. */
typedef struct {
    u8 f;
} Flag;

/* The frame counter and the player. */
extern Frame game_frame_count;
extern HeroRef current_hero;

/* The state of the game. */
extern s32 current_level;
extern s32 current_mission;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_L01_0021E980;

/* A zero vector. */
extern s32 D_00222C50;

/* The first object of the level, its cuboids, the eight orders and the kinds of orders. */
extern Obj *D_L01_00222E34;
extern Cuboid *D_L01_00222EA0;
extern SquadCommand squad_commands[];
extern SquadCommandType squad_command_types[];

extern Squad *func_0047DE20(void);
extern u8 *func_00476F70(Obj *);
extern u8 *func_0047C510(Obj *);
extern Path *func_00476ED0(Obj *);
extern void func_00496E78(s32, s32, s32);
extern void target_list_collect(u8 *, u8 *, s32, s32, vu0_q *, s32, s32, f32);
extern s32 func_0047DBE0(s32);
extern void func_L01_005A8AE8(s32, const u8 *, s32);
extern void func_L01_005A98B0(s32, vu0_q, s32, s32);
extern Info *func_0047C950(Obj *);
extern void func_0047D970(u8 *, s32);

/* The square of a vector's length, seen from above. */
static __inline__ f32 flat_length_sq(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The square of the distance between two points, seen from above. */
static __inline__ f32 flat_distance_sq(vu0_q a, vu0_q b) {
    return flat_length_sq(vu0_sub_apart_xyz(a, b));
}

/* The distance between two points, seen from above. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_apart_xyz(a, b))), saved));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(vu0_sub_apart_xyz(a, b)), vu0_ones()), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q product = vu0_mul(a, b);
    vu0_q sum = vu0_sum_slot_xyz(product, vu0_ones(), &saved[1]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The way from one point to another. */
static __inline__ vu0_q toward(vu0_q from, vu0_q to) {
    return vu0_sub_apart_xyz(to, from);
}

/* Sends both partners along the X axis of what the player stands on, one to each side. */
static __inline__ void follow_c0(Squad *net) {
    net->f1F0++;
    func_L01_005A98B0(0, vu0_add_apart_xyz(current_hero.p->ground->pos,
        vu0_scale_apart_xyz(current_hero.p->ground->fC0, vu0_const_x(0x40400000))), 1, 0);
    func_L01_005A98B0(1, vu0_add_apart_xyz(current_hero.p->ground->pos,
        vu0_scale_apart_xyz(current_hero.p->ground->fC0, vu0_const_x(0xC0400000))), 1, 0);
}

/* Where the partners aim: their own point and direction, if they have them. */
static __inline__ void aim(Squad *net, vu0_q *base, vu0_q *dir) {
    if (net->f1 != 0) {
        *base = net->f70;
        *dir = net->f80;
    }
}

/* Whether the second partner is nearer to a point than the first. */
static __inline__ s32 is_nearer(vu0_q p, Squad *net) {
    s32 r;
    f32 d0 = flat_distance_sq(p, net->f1D0[0]->pos);
    f32 d1 = flat_distance_sq(p, net->f1D0[1]->pos);

    r = d1 < d0;
    return (u8)r;
}

/* Adds what a partner's eight slots hold to the sums, unless he is away. */
static __inline__ void add_carried(Squad *net, s32 player) {
    Obj *o = net->f1D0[player];

    if (o != 0 && o->state != 0xFE && o->state != 0xFD && !(net->f1E0[player] & 1)) {
        u8 *a = func_00476F70(o);
        u8 *b = func_0047C510(net->f1D0[player]);
        s32 j;

        for (j = 0; j < 8; j++) {
            u8 *item = *(u8 **)(a + 0x50 + j * 4);
            if (item != 0) {
                net->f60 = vu0_add_apart_xyz(net->f60, *(vu0_q *)(item + 0x10));
                net->f1C++;
            }
            if (*(s32 *)(b + 0x50 + j * 4) != 0) {
                net->f20++;
            }
        }
    }
}

/* Whether the player moves. */
static __inline__ s32 is_moving(Hero *h) {
    Flag r;

    r.f = 0;
    if (h->type == 9 || 0.00040000005f < flat_length_sq(h->vel)) {
        if (current_hero.p->state != 0x37) {
            r.f = 1;
        }
    }
    return r.f;
}

/*
 * A twentieth of the player's speed. The compiler's hash of an asm holds its file name and line, and decides here which
 * stack slot each of the constants of the last part gets: keep this file's name and the lines above it.
 */
static __inline__ vu0_q pace_of(Hero *player) {
    return vu0_scale_apart_xyz(player->vel, vu0_const_x(0x3D4CCCCD));
}

/* Updates the squad once per frame: member slots and their center, the hand-out of queued squad
   commands to members, and the two spots the members should move to around the hero. */
void squad_update(void) {
    Squad *squad = func_0047DE20();

    if (squad != 0 && game_frame_count.v != squad->f4) {
        vu0_q centre;
        s32 i, count, mask;
        f32 max_distance;

        if (game_frame_count.v < squad->f14) squad->f14 = -1000;
        if (squad->f18 > game_frame_count.v) squad->f18 = game_frame_count.v;

        if ((game_frame_count.v & 0xF) == (((s32)squad >> 8) & 0xF)) {
            squad->f60 = 0;
            squad->f1C = 0;
            squad->f20 = 0;
            add_carried(squad, 0);
            add_carried(squad, 1);
            if (squad->f1C > 0) squad->f60 = vu0_scale_apart_xyz(squad->f60, vu0_float_x(1.0f / (f32)squad->f1C));
        }

        { s32 j; for (j = 3; j >= 0; j--) squad->f1C0[j] = 0; }
        squad->f3 = 0;
        {
            s32 missing = 0;
            for (i = 0; i < 4; i++) {
                if (squad->f1D0[i] != 0) {
                    if (!(squad->f1E0[i] & 1) || func_00476ED0(squad->f1D0[i]) == 0 ||
                        (func_00476ED0(squad->f1D0[i])->f4 & 0x100)) missing = 1;
                    if (!(squad->f1E0[i] & 1)) squad->f3 = 1;
                }
            }
            if (D_0021EE54 == 0 && D_0021EE58 == 0) {
                if (missing && D_L01_0021E980 == 0) func_00496E78(0, 8, 1);
                else func_00496E78(0, 8, 0);
            }
        }

        max_distance = 0.0f;
        mask = 0;
        count = 0;
        centre = *(vu0_q *)&D_00222C50;
        for (i = 0; i < 4; i++) {
            Obj *o = func_0047DE20()->f1D0[i];
            if (o != 0 && o->state != 0xFE && o->state != 0xFD && func_00476ED0(o) != 0 &&
                !(func_00476ED0(o)->f4 & 0x100)) {
                centre = vu0_add_apart_xyz(centre, o->pos);
                count++;
            }
        }
        centre = vu0_scale_apart_xyz(centre, vu0_float_x(1.0f / (f32)count));
        for (i = 0; i < 4; i++) {
            Obj *o = func_0047DE20()->f1D0[i];
            if (o != 0 && o->state != 0xFE && o->state != 0xFD && func_00476ED0(o) != 0 &&
                !(func_00476ED0(o)->f4 & 0x100)) {
                f32 dist = distance(o->pos, centre);
                if (max_distance < dist) max_distance = dist;
                mask |= *(s32 *)(*(u8 **)(o->vars + 0x1C) + 8);
            }
        }
        target_list_collect(squad->f28, squad->f100, 0x30, mask & 0xFFFF, &centre, 0, 0, max_distance + 8.0f);

        if (current_hero.p->state == 0x37 && squad->f3 != 0 && func_0047DBE0(0xB) != 0) {
            func_L01_005A8AE8(0xB, (const u8 *)current_hero.p->obj, 0);
        }

        if (current_level == 0xB && current_mission == 2 && current_hero.p->state == 0x31 &&
            squad->f1D0[0]->f69 != 6 && squad->f1D0[1]->f69 != 6) {
            Obj *m, *best = 0;
            f32 bestd = 0.0f;

            for (m = D_L01_00222E34; m != 0; m = m->next) {
                if (m->fB0 == 3 && m->cls == 0x2077) {
                    Info *info = func_0047C950(m);
                    if (info != 0 && info->f8 == 5 && info->fA != 0) {
                        f32 d = flat_distance_sq(current_hero.p->pos, m->pos);
                        if (best == 0 || d < bestd) {
                            bestd = d;
                            best = m;
                        }
                    }
                }
            }
            if (best != 0) func_0047D970((u8 *)best, 0);
        }

        { s32 seen6 = 0; s32 i; for (i = 0; i < 8; i++) {
            s32 duration = squad_command_types[squad_commands[i].f0].fC;

            if ((squad_commands[i].f10 == 0 && duration > 0 && game_frame_count.v - squad_commands[i].fC >= duration) ||
                game_frame_count.v < squad_commands[i].fC) {
                squad_commands[i].f4 = 0;
                squad_commands[i].f0 = 0;
                squad_commands[i].f8 = -1;
                squad_commands[i].f10 = 0;
                squad_commands[i].fC = 0;
                continue;
            }
            if (squad_commands[i].f0 == 6) {
                if (seen6) continue;
                seen6 = 1;
            }
            if (squad_commands[i].f0 != 0 && squad_commands[i].f10 == 0) {
                if (squad_commands[i].f0 == 1) {
                    s32 k;
                    for (k = 3; k >= 0; k--) squad->f1C0[k] = &squad_commands[i];
                    break;
                } else {
                    f32 bests = 0.0f;
                    s32 k, besti = -1;

                    for (k = 0; k < 4; k++) {
                        Obj *o = squad->f1D0[k];
                        vu0_q at;
                        f32 d, score;

                        if (o == 0 || o->state == 0xFE || o->state == 0xFD) continue;
                        if (func_00476ED0(o) == 0 || (func_00476ED0(squad->f1D0[k])->f4 & 0x100)) {
                            if (squad_commands[i].f0 != 9) continue;
                            score = 100.0f;
                        } else {
                            if (squad->f1E0[k] & 1) continue;
                            if (squad_commands[i].f0 == 9 || squad_commands[i].f4 == squad->f1D0[k] || squad->f1C0[k] != 0 ||
                                squad->f1D0[k]->f69 >= 6) continue;
                            score = 100.0f;
                        }
                        if (squad_commands[i].f4 != 0) {
                            at = squad_commands[i].f4->pos;
                        } else if (squad_commands[i].f14 >= 0) {
                            at = D_L01_00222EA0[squad_commands[i].f14].pos;
                        } else {
                            at = vu0_zero();
                        }
                        d = flat_distance(squad->f1D0[k]->pos, at);
                        score /= d < 100.0f ? d : 100.0f;
                        if (bests < score) {
                            bests = score;
                            besti = k;
                        }
                    }
                    if (besti >= 0) squad->f1C0[besti] = &squad_commands[i];
                }
            }
        } }

        {
            vu0_q vel, dir, base, old;

            vel = pace_of(current_hero.p);
            old = vu0_scale_apart_xyz(squad->f90, vu0_const_x(0x41980000));
            old = vu0_scale_apart_xyz(old, vu0_const_x(0x3D4CCCCD));
            vel = vu0_add_apart_xyz(vel, old);
            squad->f90 = vel;
            squad->fA0 = vu0_add_apart_xyz(current_hero.p->pos, vu0_scale_apart_xyz(vel, vu0_const_x(0x42495555)));
            dir = vel;
            base = current_hero.p->pos;
            aim(squad, &base, &dir);

            if (current_hero.p->ground != 0 && current_hero.p->ground->cls == 0x2607) {
                follow_c0(squad);
            } else if (current_hero.p->ground != 0 && current_hero.p->ground->cls == 0x1671) {
                squad->f1F0++;
                func_L01_005A98B0(0, vu0_add_apart_xyz(current_hero.p->ground->pos,
                    vu0_scale_apart_xyz(current_hero.p->ground->fD0, vu0_const_x(0x40400000))), 1, 0);
                func_L01_005A98B0(1, vu0_add_apart_xyz(current_hero.p->ground->pos,
                    vu0_scale_apart_xyz(current_hero.p->ground->fD0, vu0_const_x(0xC0400000))), 1, 0);
            } else if (current_hero.p->ground != 0 && current_hero.p->ground->cls == 0x2450) {
                follow_c0(squad);
            } else if (current_level == 0xB && current_mission == 2 && current_hero.p->state == 0x31) {
                squad->f1F0 = 0;
                if (squad->f1D0[0]->f69 == 6) {
                    vu0_q away;
                    func_L01_005A98B0(0, squad->f1D0[0]->pos, 1, 1);
                    away = vu0_resize_copy(toward(squad->f1D0[0]->pos, squad->f1D0[1]->pos), 4.0f);
                    func_L01_005A98B0(1, vu0_add_apart_xyz(squad->f1D0[0]->pos, away), 1, 1);
                } else if (squad->f1D0[1]->f69 == 6) {
                    vu0_q away;
                    func_L01_005A98B0(1, squad->f1D0[1]->pos, 1, 1);
                    away = vu0_resize_copy(toward(squad->f1D0[1]->pos, squad->f1D0[0]->pos), 4.0f);
                    func_L01_005A98B0(0, vu0_add_apart_xyz(squad->f1D0[1]->pos, away), 1, 1);
                } else {
                    func_L01_005A98B0(0, squad->f1D0[0]->pos, 1, 1);
                    func_L01_005A98B0(1, squad->f1D0[1]->pos, 1, 1);
                }
            } else if (current_hero.p->state == 0x98) {
                vu0_q t;
                vu0_q hi;
                vu0_q lo;

                squad->f1F0 = 0;
                t = vu0_scale_apart_xyz(current_hero.p->obj->fD0, vu0_const_x(0x40C00000));
                hi = vu0_add_apart_xyz(base, t);
                lo = vu0_sub_apart_xyz(base, t);
                if (squad->f1D0[0] != 0 && squad->f1D0[1] != 0 && is_nearer(hi, squad)) {
                    func_L01_005A98B0(1, hi, 1, 1);
                    func_L01_005A98B0(0, lo, 1, 1);
                } else {
                    func_L01_005A98B0(0, hi, 1, 1);
                    func_L01_005A98B0(1, lo, 1, 1);
                }
            } else if (is_moving(current_hero.p)) {
                vu0_q side;
                vu0_q tmp;
                vu0_q hi;
                vu0_q lo;
                f32 len;

                squad->f1F0 = 0;
                tmp = vu0_resize_at_slot(&dir, dot(dir, current_hero.p->obj->fC0));
                dir = tmp;
                if (current_hero.p->type == 0xF || current_hero.p->type == 9) len = 8.0f;
                else len = 4.0f;

                if (fabs_asm(current_hero.p->f1B8 * 2.0f) < fabs_asm(current_hero.p->f1B0)) len *= 2.0f;
                side = vu0_resize_copy(current_hero.p->obj->fD0, len);

                if (current_hero.p->type == 9) {
                    hi = vu0_add_apart_xyz(base, side);
                    lo = vu0_sub_apart_xyz(base, side);
                    tmp = vu0_scale_apart_xyz(current_hero.p->obj->fC0, vu0_const_x(0x40400000));
                    hi = vu0_add_apart_xyz(hi, tmp);
                    lo = vu0_add_apart_xyz(lo, tmp);
                } else {
                    tmp = vu0_const_x(0x42175555);
                    dir = vu0_scale_apart_xyz(dir, tmp);
                    tmp = vu0_add_apart_xyz(base, dir);
                    hi = vu0_add_apart_xyz(tmp, side);
                    lo = vu0_sub_apart_xyz(tmp, side);
                }
                if (current_hero.p->type == 0xF ||
                    (squad->f1D0[0] != 0 && squad->f1D0[1] != 0 && is_nearer(hi, squad))) {
                    func_L01_005A98B0(1, hi, 0, 1);
                    func_L01_005A98B0(0, lo, 0, 1);
                } else {
                    func_L01_005A98B0(0, hi, 0, 1);
                    func_L01_005A98B0(1, lo, 0, 1);
                }
            } else {
                func_L01_005A98B0(0, squad->fB0, 0, 1);
                func_L01_005A98B0(1, squad->fC0, 0, 1);
            }
        }
        squad->f4 = game_frame_count.v;
    }
    D_L01_0021E980 = D_L01_0021E980 - 1 > -1 ? D_L01_0021E980 - 1 : 0;
}
