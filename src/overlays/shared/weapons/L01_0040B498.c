#include "common.h"
#include "vu0.h"
#include "pal/object_callback.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct Moby40B498 Moby40B498;
typedef struct Player40B498 Player40B498;

typedef struct {
    u8 pad0[0x4C];
    s32 (*m4C)(Player40B498 *);
} PlayerVt40B498;

struct Player40B498 {
    u8 pad0[0x14];
    PlayerVt40B498 *vt;
    u8 pad18[0x374];
    s32 f38C;
    u8 pad390[0x260];
    Moby40B498 *f5F0;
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
    Player40B498 *f40;
    Moby40B498 *f44;
    Moby40B498 *f48;
} Vars40B498;

struct Moby40B498 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x34];
    u8 f55;
    u8 pad56[0x56];
    Vars40B498 *fAC;
};

extern u8 D_00220644;
extern u8 D_0022064B;
extern PalObjectCallbackNode *draw_callbacks;
extern void func_L01_0040A9F8(u8 *);

extern s32 func_005229A0(Player40B498 *, s32, s32, s32);
extern s32 func_L00_006CB920(Player40B498 *, s32);
extern void moby_set_anim_flags(Moby40B498 *, s32, s32, s32, f32);
extern f32 *func_00476690(Moby40B498 *);
extern s32 func_L00_00658420(s32);
extern void moby_joint_world_position(Moby40B498 *, s32, vu0_q *);
extern void func_L01_0040AF08(vu0_q *, Player40B498 *);
extern s32 alpha_mod_installed_count(void *, s32, s32);
extern void func_L01_0040AB18(Moby40B498 *, Player40B498 *, vu0_q);
extern void func_L01_0040AC50(Moby40B498 *, Player40B498 *, vu0_q);
extern void func_L01_0040AEB8(Moby40B498 *);
extern void func_005168E0(Player40B498 *);
extern s32 func_005229E0(Player40B498 *, s32, s32, u8 *);
extern void func_L01_0040B028(Moby40B498 *, Player40B498 *, u8 *, vu0_q);
extern void func_L01_0040B450(Moby40B498 *, Player40B498 *);
extern void func_00438F58(s32, s32);
extern void moby_set_state(Moby40B498 *, s32, s32);

/* Returns 1 when there is no player. */
static inline u8 player_missing(Player40B498 *player) { if (!player) return 1; return 0; }

/* Updates the thrown weapon in the hero's hand: keeps the throw prediction while the hero can
   throw, handles the fire messages of the weapon slot and queues the landing marker. */
void func_L01_0040B498(Moby40B498 *moby) {
    u8 message_data[0x50];
    vu0_q muzzle;
    Vars40B498 *vars = moby->fAC;
    Player40B498 *hero;
    s32 cannot_aim = 0;
    s32 message;

    u8 enabled = D_00220644;
    hero = vars->f40;
    if (enabled != 0 && hero != NULL && hero->f266D == 0 && func_005229A0(hero, 0, 1, 0) == 0 && func_L00_006CB920(hero, 0) == 0) {
        cannot_aim = 1;
        D_0022064B = cannot_aim;
    }

    if (moby->f55 & 2) {
        moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
    }

    vars->f44 = NULL;
    if (hero != NULL && cannot_aim == 0) {
        Moby40B498 *aimed_moby = hero->f5F0;
        Vars40B498 *v = moby->fAC;
        if (aimed_moby != NULL) {
            u8 kind = aimed_moby->f20;
            if (kind == 0xFE) goto held_check;
            if (kind == 0xFD) goto held_check;
            {
                f32 *health = func_00476690(aimed_moby);
                if (health != NULL && *health > 0.0f) {
                    v->f44 = hero->f5F0;
                }
            }
        }
held_check:
        if (hero->f266D != 0 && hero->f2E20 > 0.0f &&
            hero->f25CC != 0x17 && hero->f25CC != 0x18 && hero->f25CC != 0x19 && hero->f25CC != 0x1A &&
            func_L00_00658420(hero->vt->m4C(hero)) == 0) {
            vu0_q *pos = &muzzle;
            struct { u8 value; } make_effect, flag;
            Moby40B498 *held;
            moby_joint_world_position(moby, 0, pos);
            make_effect.value = 0;
            func_L01_0040AF08(pos, hero);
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
            func_L01_0040AC50(moby, hero, muzzle);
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
    if (hero->f38C >= 0x15) {
        func_005168E0(hero);
    }
    if (cannot_aim != 0) {
        return;
    }

    message = func_005229E0(hero, 0, 1, message_data);
    if (message == 8) {
        Moby40B498 *m = vars->f48;
        if (m != NULL && m->f20 != 0xFE && m->f20 != 0xFD) goto state4;
        func_L01_0040B028(moby, hero, message_data, muzzle);
        goto end_state;
    }
state4:
    if (message == 4) {
        func_L01_0040B450(moby, hero);
    }
end_state:

    if (message != 8 || hero->f265A == 0) {
        Vars40B498 *v = moby->fAC;
        if (v->f3C >= 0) {
            func_00438F58(v->f3C, hero->f2F00);
            v->f3C = -1;
        }
    }
    moby_set_state(moby, 1, -1);

check_draw:
    if (hero->f266D != 0) {
        callback_list_append(&draw_callbacks, (PalObjectCallback)func_L01_0040A9F8, moby);
    }
}
