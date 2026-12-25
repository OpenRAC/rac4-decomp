/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Moby Moby;
typedef struct Body Body;

typedef struct {
    u8 pad0[0x50];
    u32 f50;
} Item;

typedef struct {
    u8 f;
} Flag;

typedef struct {
    s32 f0;
    Item *f4;
} Hand;

typedef struct {
    vu0_q f0, f10, f20;
    u8 pad30[0x1848 - 0x30];
    Moby *f1848;
    u8 pad184C[0x25CC - 0x184C];
    s32 f25CC;
    u8 pad25D0[0x266D - 0x25D0];
    u8 f266D;
    u8 pad266E[0x2F28 - 0x266E];
    Hand *f2F28;
} Player;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8;
    u8 padA9[3];
    s32 fAC;
} Beam;

typedef struct {
    s32 f0, f4;
    u8 pad8[0xA];
    u8 f12, f13;
    u8 pad14[0x20];
    s32 *f34[4];
    u8 pad44[0xC];
    vu0_q f50;
} Vars;

struct Moby {
    vu0_q f0, f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
};

typedef struct {
    u8 pad0[0x10];
    Moby *(*f10)(Body *);
} Methods;

struct Body {
    u32 f0;
    u8 pad4[0x10];
    Methods *f14;
};

typedef struct {
    u8 pad0[0xC];
    s32 (*fC)(Moby *);
    s32 f10;
    s32 (*f14)(Moby *);
} Hook;

extern u32 D_0021DB4C;
extern s32 D_00220620;
extern s32 D_00220628;
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Body *guber_find_by_id(u32);
extern Player *func_L00_006A9190(s32);
extern void func_L01_0044B4E0(Moby *, vu0_q);
extern void func_L01_0044BA80(Moby *, Moby *, vu0_q);
extern void func_L01_0044BF70(Hook *, Moby *, Moby *, vu0_q);
extern Moby *func_L01_0044C2B0(Moby *, vu0_q, vu0_q);
extern s32 func_L01_00626740(s32, Moby *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Points a beam at its target and hits it, or lets the beam fade when there is none. */
void func_L01_0044C358(Moby *moby, Moby *target, vu0_q pos, vu0_q reach) {
    Vars *vars = moby->fAC;
    Player *player;
    vu0_q end;
    s32 hit;

    player = vars->f0 != -1 ? func_L00_006A9190(vars->f0) : NULL;
    hit = 0;
    end = pos;
    end = vu0_add_xyz(end, reach);
    if (func_L01_00626740(0, moby) == 0) {
        sound_play_moby(0, 4, moby);
    }
    if (player == NULL || player->f266D != 0) {
        if (target == NULL) {
            target = func_L01_0044C2B0(moby, pos, end);
        }
        if (player != NULL && target != NULL) {
            player->f1848 = target;
        }
    } else {
        Flag holds;

        holds.f = 0;

        if (player->f25CC != 0x9B && player->f2F28 != NULL) {
            holds.f = player->f2F28->f4 != NULL;
        }
        if (holds.f) {
        Body *body = guber_find_by_id(player->f2F28->f4->f50 ^ D_0021DB4C);

        if (body != NULL && ((body->f0 & D_00220628) >> D_00220620) == 6 && body->f14->f10(body) != NULL &&
            body->f14->f10(body)->fBC == 0x253A) {
            target = body->f14->f10(body);
        }
        }
    }
    if (target != NULL) {
        Hook *hook = class_vtable_get(target->fBC, 0xC, 0x28);

        if (hook != NULL) {
            Flag can;

            can.f = 0;

            if (hook->fC(target) == 0) {
                can.f = hook->f14(target) == 0;
            }
            if (can.f) {
                if (player == NULL || 0.0f <= dot(unit_of(vu0_sub_xyz(target->f10, pos)), player->f20)) {
                    func_L01_0044BF70(hook, moby, target, pos);
                    hit = 1;
                } else {
                    vars->f4 = 0;
                }
            } else {
                vars->f4 = 0;
            }
        }
    }
    if (hit == 0) {
        s32 i;

        if (vars != NULL && vars->f12 != 0) {
            qzero_f4(&vars->f50);
            vars->f4 = 0;
            vars->f12 = 0;
            vars->f13 = 0;
        }
        for (i = 0; i < 4; i++) {
            Beam *beam = (Beam *)((u8 *)vars + i * 0x80);

            beam->fAC = *vars->f34[i] - 3;
            beam->fA8 = 1;
        }
        func_L01_0044BA80(moby, NULL, pos);
        func_L01_0044B4E0(moby, pos);
    }
}
