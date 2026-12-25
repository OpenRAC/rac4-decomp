/* PAL version of func_L01_0040B498: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*m4C)(Player *);
} PlayerVt;

struct Player {
    u8 pad0[0x14];
    PlayerVt *vt;
    u8 pad18[0x374];
    s32 f38C;
    u8 pad390[0x260];
    Moby *f5F0;
    u8 pad5F4[0x1FD8];
    s32 f25CC;
    u8 pad25D0[0x8A];
    u8 f265A;
    u8 pad265B[0x12];
    u8 f266D;
    u8 pad266E[0x76];
    void *f26E4;
    u8 pad26E8[0x738];
    f32 f2E20;
    u8 pad2E24[0xAA];
    u8 f2ECE;
    u8 pad2ECF;
    u8 f2ED0;
    u8 pad2ED1[0x2F];
    s32 f2F00;
};

typedef struct {
    u8 pad0[0x3C];
    s32 f3C;
    Player *f40;
    Moby *f44;
    Moby *f48;
} Vars;

struct Moby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x34];
    u8 f55;
    u8 pad56[0x56];
    Vars *fAC;
};

extern u8 D_L01_002206F4;
extern u8 D_L01_002206FB;
extern PalObjectCallbackNode *D_L01_00222B9C;
extern void func_L01_0040A9F8(u8 *);
extern s32 func_00523B98(Player *, s32, s32, s32);
extern s32 func_L00_006CF328(Player *, s32);
extern void func_00474260(Moby *, s32, s32, s32, f32);
extern f32 *func_00476F70(Moby *);
extern s32 func_L00_006263E8(s32);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern void func_L01_0040B9C0(vu0_q *, Player *);
extern s32 alpha_mod_installed_count(void *, s32, s32);
extern void func_L01_0040AB18(Moby *, Player *, vu0_q);
extern void func_L01_0040B708(Moby *, Player *, vu0_q);
extern void func_L01_0040AEB8(Moby *);
extern void func_005179B0(Player *);
extern s32 func_00523BD8(Player *, s32, s32, u8 *);
extern void func_L01_0040BAE0(Moby *, Player *, u8 *, vu0_q);
extern void func_L01_0040B450(Moby *, Player *);
extern void func_00439550(s32, s32);
extern void func_L01_00591BD8(Moby *, s32, s32);
static inline u8 player_missing(Player *player) { if (!player) return 1; return 0; }

/* Updates the thrown weapon in the hero's hand: keeps the throw prediction while the hero can
   throw, handles the fire messages of the weapon slot and queues the landing marker. */
void func_L01_0040BF58(Moby *moby) {
    u8 message_data[0x50];
    vu0_q muzzle;
    Vars *vars = moby->fAC;
    Player *hero;
    s32 cannot_aim = 0;
    s32 message;

    u8 enabled = D_L01_002206F4;
    hero = vars->f40;
    if (enabled != 0 && hero != NULL && hero->f266D == 0 && func_00523B98(hero, 0, 1, 0) == 0 && func_L00_006CF328(hero, 0) == 0) {
        cannot_aim = 1;
        D_L01_002206FB = cannot_aim;
    }

    if (moby->f55 & 2) {
        func_00474260(moby, 1, 2, 0, 0.0f);
    }

    vars->f44 = NULL;
    if (hero != NULL && cannot_aim == 0) {
        Moby *aimed_moby = hero->f5F0;
        Vars *v = moby->fAC;
        if (aimed_moby != NULL) {
            u8 kind = aimed_moby->f20;
            if (kind == 0xFE) goto held_check;
            if (kind == 0xFD) goto held_check;
            {
                f32 *health = func_00476F70(aimed_moby);
                if (health != NULL && *health > 0.0f) {
                    v->f44 = hero->f5F0;
                }
            }
        }
held_check:
        if (hero->f266D != 0 && hero->f2E20 > 0.0f &&
            hero->f25CC != 0x17 && hero->f25CC != 0x18 && hero->f25CC != 0x19 && hero->f25CC != 0x1A &&
            func_L00_006263E8(hero->vt->m4C(hero)) == 0) {
            vu0_q *pos = &muzzle;
            struct { u8 value; } make_effect, flag;
            Moby *held;
            func_0046D258(moby, 0, pos);
            make_effect.value = 0;
            func_L01_0040B9C0(pos, hero);
            flag.value = 0;
            held = vars->f44;
            if (hero->f25CC == 1 || hero->f25CC == 0x1D || hero->f2ECE != 0 || hero->f2ED0 != 0) {
                flag.value = 1;
            }
            if (flag.value == 0 && held == NULL && alpha_mod_installed_count(hero->f26E4, 7, 3) != 0) {
                make_effect.value = 1;
            }
            if (make_effect.value != 0) {
                func_L01_0040AB18(moby, hero, muzzle);
            }
            func_L01_0040B708(moby, hero, muzzle);
        }
    }

    switch (moby->f20) {
    default:
        goto check_draw;
    case 0:
        func_L01_0040AEB8(moby);
        hero = vars->f40;
        break;
    case 1:
        break;
    }

    if ((u8)player_missing(hero) != 0) {
        return;
    }
    if (hero->f38C >= 0x12) {
        func_005179B0(hero);
    }
    if (cannot_aim != 0) {
        return;
    }

    message = func_00523BD8(hero, 0, 1, message_data);
    if (message == 8) {
        Moby *m = vars->f48;
        if (m != NULL && m->f20 != 0xFE && m->f20 != 0xFD) goto state4;
        func_L01_0040BAE0(moby, hero, message_data, muzzle);
        goto end_state;
    }
state4:
    if (message == 4) {
        func_L01_0040B450(moby, hero);
    }
end_state:

    if (message != 8 || hero->f265A == 0) {
        Vars *v = moby->fAC;
        if (v->f3C >= 0) {
            func_00439550(v->f3C, hero->f2F00);
            v->f3C = -1;
        }
    }
    func_L01_00591BD8(moby, 1, -1);

check_draw:
    if (hero->f266D != 0) {
        func_00449A28(&D_L01_00222B9C, (PalObjectCallback)func_L01_0040A9F8, moby);
    }
}
