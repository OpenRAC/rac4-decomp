/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Obj {
    u8 pad0[0x10];
    vu0_q pos;          /* 0x10 */
    u8 state;           /* 0x20 */
    u8 pad21[7];
    struct Obj *next;   /* 0x28 */
    u8 pad2C[0x69 - 0x2C];
    u8 f69;             /* 0x69 */
    u8 pad6A[0xAC - 0x6A];
    u8 *vars;           /* 0xAC */
    u8 fB0;             /* 0xB0 */
    u8 padB1[0x0B];
    s16 cls;            /* 0xBC */
    vu0_q fC0, fD0;     /* 0xC0, 0xD0 */
} Obj;

typedef struct {
    s32 f0;
    Obj *f4;
    s32 f8, fC, f10, f14;
} SquadCommand;

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA[2];
    s32 fC;
    u8 pad10[16];
} SquadCommandType;

typedef struct {
    u8 f0, f1, pad2, f3;
    s32 f4, f8;
    u8 padC[8];
    s32 f14, f18, f1C, f20;
    u8 pad24[4];
    u8 f28[0x38];
    vu0_q f60, f70, f80, f90, fA0, fB0, fC0;
    u8 padD0[0x30];
    u8 f100[0xC0];
    SquadCommand *f1C0[4];
    Obj *f1D0[4];
    s32 f1E0[4];
    s32 f1F0;
} Squad;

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
    Obj *ground;        /* 0x2EC */
    u8 pad2F0[0x25CC - 0x2F0];
    s32 state, step, type;  /* 0x25CC */
    u8 pad25D8[0x2EF0 - 0x25D8];
    Obj *obj;           /* 0x2EF0 */
} Hero;

typedef struct { u8 pad0[8]; s16 f8; u8 fA; } Info;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

extern Squad *func_0047D4E8(void);
extern u8 *func_00476690(Obj *);
extern u8 *func_0047BBD8(Obj *);
typedef struct { u8 pad0[4]; s32 f4; } Path;
extern Path *func_004765F0(Obj *);
extern void func_L00_006295A0(s32, s32, s32);
extern void target_list_collect(u8 *, u8 *, s32, s32, vu0_q *, s32, s32, f32);
extern s32 func_0047D2A8(s32);
extern void func_L01_005A4770(s32, const u8 *, s32);
extern void func_L01_005A5538(s32, vu0_q, s32, s32);
extern Info *func_L00_005F1AE8(Obj *);
extern void func_0047D038(u8 *, s32);

extern struct { s32 v; } game_frame_count;
extern s32 D_0021E900, D_0021E824, D_0021E828, current_level, current_mission;
extern struct { Hero *p; } current_hero;
extern s32 D_00222B50;
extern Obj *D_00222D34;
extern Cuboid *level_cuboids;
extern SquadCommand squad_commands[];
extern SquadCommandType squad_command_types[];

static __inline__ f32 flat_length_sq(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 flat_distance_sq(vu0_q a, vu0_q b) {
    return flat_length_sq(vu0_sub_apart_xyz(a, b));
}

static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_apart_xyz(a, b))), saved));
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(vu0_sub_apart_xyz(a, b)), vu0_ones()), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q product = vu0_mul(a, b);
    vu0_q sum = vu0_sum_slot_xyz(product, vu0_ones(), &saved[1]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ vu0_q toward(vu0_q from, vu0_q to) {
    return vu0_sub_apart_xyz(to, from);
}

static __inline__ void follow_c0(Squad *net) {
    net->f1F0++;
    func_L01_005A5538(0, vu0_add_apart_xyz(current_hero.p->ground->pos,
        vu0_scale_apart_xyz(current_hero.p->ground->fC0, vu0_const_x(0x40400000))), 1, 0);
    func_L01_005A5538(1, vu0_add_apart_xyz(current_hero.p->ground->pos,
        vu0_scale_apart_xyz(current_hero.p->ground->fC0, vu0_const_x(0xC0400000))), 1, 0);
}

/* where the players aim: the net's own point and direction, if it has them */
static __inline__ void aim(Squad *net, vu0_q *base, vu0_q *dir) {
    if (net->f1 != 0) {
        *base = net->f70;
        *dir = net->f80;
    }
}

static __inline__ s32 is_nearer(vu0_q p, Squad *net) {
    s32 r;
    f32 d0 = flat_distance_sq(p, net->f1D0[0]->pos);
    f32 d1 = flat_distance_sq(p, net->f1D0[1]->pos);

    r = d1 < d0;
    return (u8)r;
}

/* Adds what the player's eight slots hold to the team's sums, unless he is away. */
static __inline__ void add_carried(Squad *net, s32 player) {
    Obj *o = net->f1D0[player];

    if (o != 0 && o->state != 0xFE && o->state != 0xFD && !(net->f1E0[player] & 1)) {
        u8 *a = func_00476690(o);
        u8 *b = func_0047BBD8(net->f1D0[player]);
        s32 j;

        for (j = 0; j < 8; j++) {
            u8 *item = *(u8 **)(a + 0x50 + j * 4);
            if (item != 0) {
                net->f60 = vu0_add_apart_xyz(net->f60, *(vu0_q *)(item + 0x10));
                net->f1C++;
            }
            if (*(s32 *)(b + 0x50 + j * 4) != 0) net->f20++;
        }
    }
}

typedef struct { u8 f; } Flag;

static __inline__ s32 is_moving(Hero *h) {
    Flag r;

    r.f = 0;
    if (h->type == 9 || 0.0002777778f < flat_length_sq(h->vel)) {
        if (current_hero.p->state != 0x37) r.f = 1;
    }
    return r.f;
}

/* Updates the squad once per frame: member slots and their center, the hand-out of queued squad
   commands to members, and the two spots the members should move to around the hero. */
void squad_update(void) {
    Squad *squad = func_0047D4E8();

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
                    if (!(squad->f1E0[i] & 1) || func_004765F0(squad->f1D0[i]) == 0 ||
                        (func_004765F0(squad->f1D0[i])->f4 & 0x100)) missing = 1;
                    if (!(squad->f1E0[i] & 1)) squad->f3 = 1;
                }
            }
            if (D_0021E824 == 0 && D_0021E828 == 0) {
                if (missing && D_0021E900 == 0) func_L00_006295A0(0, 8, 1);
                else func_L00_006295A0(0, 8, 0);
            }
        }

        max_distance = 0.0f;
        mask = 0;
        count = 0;
        centre = *(vu0_q *)&D_00222B50;
        for (i = 0; i < 4; i++) {
            Obj *o = func_0047D4E8()->f1D0[i];
            if (o != 0 && o->state != 0xFE && o->state != 0xFD && func_004765F0(o) != 0 &&
                !(func_004765F0(o)->f4 & 0x100)) {
                centre = vu0_add_apart_xyz(centre, o->pos);
                count++;
            }
        }
        centre = vu0_scale_apart_xyz(centre, vu0_float_x(1.0f / (f32)count));
        for (i = 0; i < 4; i++) {
            Obj *o = func_0047D4E8()->f1D0[i];
            if (o != 0 && o->state != 0xFE && o->state != 0xFD && func_004765F0(o) != 0 &&
                !(func_004765F0(o)->f4 & 0x100)) {
                f32 dist = distance(o->pos, centre);
                if (max_distance < dist) max_distance = dist;
                mask |= *(s32 *)(*(u8 **)(o->vars + 0x1C) + 8);
            }
        }
        target_list_collect(squad->f28, squad->f100, 0x30, mask & 0xFFFF, &centre, 0, 0, max_distance + 8.0f);

        if (current_hero.p->state == 0x37 && squad->f3 != 0 && func_0047D2A8(0xB) != 0) {
            func_L01_005A4770(0xB, (const u8 *)current_hero.p->obj, 0);
        }

        if (current_level == 0xB && current_mission == 2 && current_hero.p->state == 0x31 &&
            squad->f1D0[0]->f69 != 6 && squad->f1D0[1]->f69 != 6) {
            Obj *m, *best = 0;
            f32 bestd = 0.0f;

            for (m = D_00222D34; m != 0; m = m->next) {
                if (m->fB0 == 3 && m->cls == 0x2077) {
                    Info *info = func_L00_005F1AE8(m);
                    if (info != 0 && info->f8 == 5 && info->fA != 0) {
                        f32 d = flat_distance_sq(current_hero.p->pos, m->pos);
                        if (best == 0 || d < bestd) {
                            bestd = d;
                            best = m;
                        }
                    }
                }
            }
            if (best != 0) func_0047D038((u8 *)best, 0);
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
                        if (func_004765F0(o) == 0 || (func_004765F0(squad->f1D0[k])->f4 & 0x100)) {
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
                            at = level_cuboids[squad_commands[i].f14].pos;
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

            vel = vu0_scale_apart_xyz(current_hero.p->vel, vu0_const_x(0x3D4CCCCD));
            old = vu0_scale_apart_xyz(squad->f90, vu0_const_x(0x41980000));
            old = vu0_scale_apart_xyz(old, vu0_const_x(0x3D4CCCCD));
            vel = vu0_add_apart_xyz(vel, old);
            squad->f90 = vel;
            squad->fA0 = vu0_add_apart_xyz(current_hero.p->pos, vu0_scale_apart_xyz(vel, vu0_const_x(0x42700000)));
            dir = vel;
            base = current_hero.p->pos;
            aim(squad, &base, &dir);

            if (current_hero.p->ground != 0 && current_hero.p->ground->cls == 0x2607) {
                follow_c0(squad);
            } else if (current_hero.p->ground != 0 && current_hero.p->ground->cls == 0x1671) {
                squad->f1F0++;
                func_L01_005A5538(0, vu0_add_apart_xyz(current_hero.p->ground->pos,
                    vu0_scale_apart_xyz(current_hero.p->ground->fD0, vu0_const_x(0x40400000))), 1, 0);
                func_L01_005A5538(1, vu0_add_apart_xyz(current_hero.p->ground->pos,
                    vu0_scale_apart_xyz(current_hero.p->ground->fD0, vu0_const_x(0xC0400000))), 1, 0);
            } else if (current_hero.p->ground != 0 && current_hero.p->ground->cls == 0x2450) {
                follow_c0(squad);
            } else if (current_level == 0xB && current_mission == 2 && current_hero.p->state == 0x31) {
                squad->f1F0 = 0;
                if (squad->f1D0[0]->f69 == 6) {
                    vu0_q away;
                    func_L01_005A5538(0, squad->f1D0[0]->pos, 1, 1);
                    away = vu0_resize_copy(toward(squad->f1D0[0]->pos, squad->f1D0[1]->pos), 4.0f);
                    func_L01_005A5538(1, vu0_add_apart_xyz(squad->f1D0[0]->pos, away), 1, 1);
                } else if (squad->f1D0[1]->f69 == 6) {
                    vu0_q away;
                    func_L01_005A5538(1, squad->f1D0[1]->pos, 1, 1);
                    away = vu0_resize_copy(toward(squad->f1D0[1]->pos, squad->f1D0[0]->pos), 4.0f);
                    func_L01_005A5538(0, vu0_add_apart_xyz(squad->f1D0[1]->pos, away), 1, 1);
                } else {
                    func_L01_005A5538(0, squad->f1D0[0]->pos, 1, 1);
                    func_L01_005A5538(1, squad->f1D0[1]->pos, 1, 1);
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
                    func_L01_005A5538(1, hi, 1, 1);
                    func_L01_005A5538(0, lo, 1, 1);
                } else {
                    func_L01_005A5538(0, hi, 1, 1);
                    func_L01_005A5538(1, lo, 1, 1);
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
                    tmp = vu0_const_x(0x42340000);
                    dir = vu0_scale_apart_xyz(dir, tmp);
                    tmp = vu0_add_apart_xyz(base, dir);
                    hi = vu0_add_apart_xyz(tmp, side);
                    lo = vu0_sub_apart_xyz(tmp, side);
                }
                if (current_hero.p->type == 0xF ||
                    (squad->f1D0[0] != 0 && squad->f1D0[1] != 0 && is_nearer(hi, squad))) {
                    func_L01_005A5538(1, hi, 0, 1);
                    func_L01_005A5538(0, lo, 0, 1);
                } else {
                    func_L01_005A5538(0, hi, 0, 1);
                    func_L01_005A5538(1, lo, 0, 1);
                }
            } else {
                func_L01_005A5538(0, squad->fB0, 0, 1);
                func_L01_005A5538(1, squad->fC0, 0, 1);
            }
        }
        squad->f4 = game_frame_count.v;
    }
    D_0021E900 = D_0021E900 - 1 > -1 ? D_0021E900 - 1 : 0;
}
