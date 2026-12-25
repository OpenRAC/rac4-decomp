/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    u8 *f24;
    u8 pad28[8];
    u8 f30;
    u8 pad31[0x3F];
    f32 f70;
    u8 pad74[0x28];
    s32 f9C;
    u8 padA0[0xC];
    u8 *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;

typedef struct {
    u8 pad0[0x14];
    u8 *f14;
    u8 pad18[8];
    vu0_q f20[4];
    u8 pad60[0x40];
    vu0_q fA0;
} Hero;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    Moby *f20;
    s16 f24;
    u8 f26;
    u8 f27;
    s32 f28;
    Hero *f2C;
} Vars;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E];
    u8 f26;
    u8 pad27[0xB];
    u16 f32;
    f32 f34;
    u8 pad38[0x18];
} AnimEvent;

typedef struct {
    u8 pad0[0x210];
    u16 f210[8][9];
} Counts;

typedef struct {
    s16 indices[64];
} List;

extern Counts D_0036D600;
extern List D_002765F8[];
extern vu0_q D_00220CF0;
extern vu0_q D_00220D10;
extern vu0_q D_00220D30;
vu0_q *D_00220D00 = &D_00220CF0;
vu0_q *D_00220D20 = &D_00220D10;
vu0_q *D_00220D40 = &D_00220D30;

extern void hero_find_moby_owner(Moby *, Hero **);
extern s32 func_005229E0(Hero *, s32, s32, AnimEvent *);
extern Moby *func_0041AC68(u32, u32);
extern s32 func_00453568(u8 *);
extern void func_005165F8(Hero *, s32);
extern s32 func_00546940(u32);
extern s32 hero_play_sound(Hero *, s32, s32);
extern void func_004E9498(Hero *, void *, Vars *, f32, f32, s32, f32, f32, s32);
extern s32 func_L41_005F2E08(Hero *, s32, s32);
extern void func_0041A4A0(vu0_q *, Moby *, vu0_q *);
extern void func_00477A98(Moby *, short *, short);
extern void moby_delete(Moby *);
extern s32 timer_tick_short(s16 *);
extern s32 func_L00_006CE468(Hero *);
extern Moby *func_0041A7A8(Moby *, Hero *, vu0_q *, vu0_q *, s32, u32);

#define H8(o) (*(u8 *)((u8 *)hero + (o)))
#define H32(o) (*(s32 *)((u8 *)hero + (o)))

/* Adds a step to a place in memory. */
static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

/* Per-tick update of the held mine launcher: keeps a mine in the player's hand, launches it when the player fires,
 * follows the player's state and animation events and removes the held mine when the weapon is put away. */
void func_L41_003C6610(Moby *moby) {
    vu0_q offset[1];
    AnimEvent anim;
    Vars *vars;
    Hero *hero;
    s32 action;

    if (moby == 0) {
        return;
    }
    vars = (Vars *)moby->fAC;
    if (moby->f20 == 0) {
        hero_find_moby_owner(moby, &vars->f2C);
    }
    hero = vars->f2C;
    if (hero == 0) {
        return;
    }
    vars->f10 = *(vu0_q *)((u8 *)hero + 0x750);
    add_to(&vars->f10, moby->f20 == 3 ? vu0_turn(*D_00220D40, moby->fC0) : vu0_turn(*D_00220D00, moby->fC0));
    offset[0] = vu0_turn4(*D_00220D20, hero->f20);
    vars->f0 = offset[0];
    add_to(&vars->f0, hero->fA0);
    if (vars->f20 != 0) {
        if (moby->f20 == 3) {
            vars->f20->f70 += *(f32 *)(vars->f20->f24 + 0x24) * 0.05f;
        } else {
            vars->f20->f70 = *(f32 *)(vars->f20->f24 + 0x24) * 0.3f;
        }
        vars->f20->f9C = 0;
    }
    if (vars->f20 == 0 || vars->f20->f20 == 0xFE || vars->f20->f20 == 0xFD) {
        vars->f20 = 0;
    }
    action = func_005229E0(hero, 0, 1, &anim);
    if (action == 8) {
        vars->f27 = 0x14;
        vars->f28 = anim.f32;
        if (0.0f <= anim.f34) {
            Moby *shot = func_0041AC68(anim.f26, (s32)anim.f34);
            if (shot != 0) {
                *(s32 *)(shot->fAC + 0xA0) = -1;
                shot->f30 = 0xFF;
            }
        }
    }
    func_00453568(&vars->f26);
    if (func_00453568(&vars->f27) != 0) {
        H8(0x2665) = 0;
    }
    if (H32(0x25CC) == 1) {
        (*(void (**)(Hero *, s32, s32, s32, s32))(hero->f14 + 0x3C))(hero, 0x1D, 1, 0, 1);
    }
    if (H32(0x25CC) == 0x1D && action == 8) {
        func_005165F8(hero, -1);
        H8(0x2665) = 1;
        D_0036D600.f210[H32(0x2F10)][func_00546940(6)]++;
    }
    if ((H8(0x265A) != 0 && H32(0x38C) == 5) || (H32(0x25CC) == 0x22 && H32(0x370) == 5)) {
        moby->f20 = 3;
    }
    if (vars->f26 == 0) {
        if ((H32(0x25CC) != 0x22 && H8(0x265A) != 0 && H32(0x38C) == 0x11) || (H32(0x25CC) == 0x22 && H32(0x370) == 0x10) ||
            (moby->f20 == 3 && H8(0x265A) == 0 && H32(0x25CC) != 0x22)) {
            hero_play_sound(hero, 0x10, 0);
            moby->f20 = 4;
        }
    }
    if (vars->f20 != 0 && H8(0x2664) == 0) {
        func_004E9498(hero, vars->f20->fAC + 0x40, vars, 1.5f, 7.0f, 0, 0.100000009f, 0.00327777792f, 0);
    }
    if (hero != 0 && H32(0x2314) == 3) {
        moby->f20 = 7;
    }
    switch (moby->f20) {
    case 0:
        vars->f20 = 0;
        vars->f24 = 7;
        if (*((u8 *)moby + 0x55) & 2) {
            moby->f20 = 2;
        } else {
            moby->f20 = 1;
        }
    case 1:
        if (*((u8 *)moby + 0x55) & 2) {
            moby->f20 = 2;
        }
        break;
    case 3:
        if (H8(0x2ECF) == 0) {
            break;
        }
        H8(0x2ECF) = 0;
        {
            vu0_q target = *(vu0_q *)((u8 *)hero + 0x24D0);

            if (vec_x(target) != 0.0f) {
                vars->f10 = target;
                vars->f20->f10 = *(vu0_q *)((u8 *)hero + 0x24D0);
            }
        }
        moby->f20 = 4;
    case 4:
        if (vars->f20 != 0) {
            u8 *shot;
            func_L41_005F2E08(hero, 6, 1);
            shot = vars->f20->fAC;
            *(u16 *)(shot + 0xC2) = vars->f28;
            func_0041A4A0(&vars->f10, vars->f20, (vu0_q *)(shot + 0x40));
            vars->f20->f70 = *(f32 *)(vars->f20->f24 + 0x24);
            vars->f20->f9C = 1;
            vars->f26 = 7;
            func_00477A98(vars->f20, D_002765F8[H32(0x2F10)].indices, 0x3F);
            vars->f20 = 0;
            vars->f24 = 10;
            moby->f20 = 5;
        }
        break;
    case 5:
        if (vars->f27 == 0) {
            H8(0x2665) = 0;
            moby->f20 = 2;
        }
        break;
    case 6:
        moby->f20 = 7;
        break;
    case 7:
        if (vars->f20 != 0) {
            moby_delete(vars->f20);
            vars->f20 = 0;
        }
        break;
    }
    timer_tick_short(&vars->f24);
    if (vars->f20 != 0) {
        vars->f20->f10 = vars->f10;
    } else if (vars->f24 == 0) {
        if (func_L00_006CE468(hero) != 0) {
            vu0_q v = 0;

            vars->f20 = func_0041A7A8(moby, hero, &vars->f10, &v, anim.f4, 0xFFFFFFFF);
        }
    }
}
