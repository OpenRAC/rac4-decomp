/* cflags: -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u32 kind;
    s32 f4;
    s32 sender;
} Msg;

typedef struct {
    u8 pad00[4];
    s32 f4;
    u8 pad08[4];
    s32 fC;
    s32 f10;
    u8 pad14[0x20];
    s32 f34;
    s32 f38;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q rot[3];
    vu0_q fF0;
} Moby;

typedef struct Hero Hero;
typedef s32 (*Fn4C)(Hero *);

typedef struct {
    u8 pad00[0x4C];
    Fn4C f4C;
} Table;

struct Hero {
    u8 pad00[0x14];
    Table *f14;
    u8 pad18[0x22D8];
    s32 f22F0;
    u8 pad22F4[0x24];
    s32 f2318;
    u8 pad231C[0x351];
    u8 f266D;
    u8 pad266E[0x76];
    s32 f26E4;
};

typedef struct {
    u8 pad00[0x1C];
    u8 f1C;
    u8 pad1D[0x32 - 0x1D];
    u8 f32;
} Mode;

extern s32 *D_00220890[1];
extern Mode *match_rules;
extern void func_00430C10(void);
extern void func_00430D08(void);
extern void func_00430DF0(void);
s32 D_002211F8 = 0;
void (*D_00221200[3])(void) = {func_00430C10, func_00430D08, func_00430DF0};
extern f32 D_00220800[2];
extern void func_0053CB20(Msg *, void *, s32);
extern void func_L01_00427140(vu0_q *, vu0_q *);
extern void matrix_get_euler_angles(vu0_q *, vu0_q *);
extern Hero *func_00510C58(s32);
extern void sound_play_class_on_moby(s32, s32, Moby *, s32);
extern s32 func_00548DA0(s32, s32);
extern void func_00522AF8(Hero *, s32, s32, s32);
extern s32 weapon_get_max_ammo(s32, s32);
extern void weapon_set_ammo(s32, s32, s32);
extern void func_00549458(s32, s32, s32);
extern void func_00496CB0(s32, s32);
extern void func_L01_004281E8(Moby *, s32);
extern void func_L01_004282D8(Moby *, s32);
extern void message_request_once(s32, s32, s32);
extern void func_L01_00427EF0(Moby *);
extern void moby_set_state(Moby *, s32, s32);

/* Whether a message comes from the host of the game. */
static __inline__ s32 is_from_host(Msg *msg) {
    struct { u8 f; } r;

    r.f = 0;
    if (msg != 0) {
        r.f = msg->sender == *D_00220890[0];
    }
    return r.f;
}

/* Handles a network message for this pickup: the host's copy moves it, every other message
 * either gives its contents to the player named in it, updates its bit masks or removes it. */
void func_L01_00427200(Moby *moby, Msg *msg) {
    Vars *vars = moby->vars;
    Hero *hero;
    s32 owner;
    s32 i;

    if (is_from_host(msg)) {
        if ((msg->kind & 0xF) == 0) {
            f32 a[3];
            f32 b[3];
            vu0_q quad;

            func_0053CB20(msg, a, 0xC);
            func_0053CB20(msg, b, 0xC);
            {
                f32 y = a[1];
                vu0_q xy = vu0_pair_mixed(a[0], y);
                vu0_q zw = vu0_z_and_zero(a[2]);
                vu0_q turn_xy = vu0_load_pair(b[0], b[1]);
                vu0_q turn_zw = vu0_load_pair(b[2], 0.0f);

                moby->pos = vu0_join(xy, zw);
                quad = vu0_join(turn_xy, turn_zw);
            }
            func_L01_00427140(moby->rot, &quad);
            matrix_get_euler_angles(moby->rot, &moby->fF0);
            func_0053CB20(msg, &vars->fC, 4);
            func_0053CB20(msg, &vars->f10, 4);
        }
    } else {
        switch (msg->kind & 0xF) {
        case 0:
            vars->f34 = 0;
            vars->f38 = 0x1E;
            func_0053CB20(msg, &owner, 4);
            hero = func_00510C58(owner);
            if (hero) {
                if (hero->f266D) {
                    sound_play_class_on_moby(0, 0, moby, 0x1AFC);
                }
                vars->f4 = owner;
                D_002211F8 = 0;
                for (i = 2; i < 0x14; i++) {
                    if (i == 0xD && match_rules->f1C == 0) {
                        continue;
                    }
                    if (vars->fC >> i & 1) {
                        if (!(u8)func_00548DA0(hero->f26E4, i)) {
                            func_00522AF8(hero, i, 0, -1);
                        } else {
                            s32 n = weapon_get_max_ammo(hero->f26E4, i);

                            if (n) {
                                weapon_set_ammo(hero->f26E4, i, n);
                            }
                        }
                    }
                    if ((vars->f10 >> i & 1) && match_rules->f32 == 0) {
                        func_00549458(hero->f26E4, i, hero->f2318 == i ? hero->f22F0 : 0);
                    }
                }
                if (hero->f266D) {
                    s32 slot = hero->f14->f4C(hero);

                    func_00496CB0(slot, 0x2331);
                    func_L01_004281E8(moby, slot);
                    func_L01_004282D8(moby, slot);
                    D_00220800[slot] = 6.0f;
                    message_request_once(0x29A2, 0x319, 2);
                }
                moby_set_state(moby, 3, -1);
            }
            break;
        case 1:
            func_0053CB20(msg, &vars->fC, 4);
            func_0053CB20(msg, &vars->f10, 4);
            func_L01_00427EF0(moby);
            moby_set_state(moby, 5, -1);
            break;
        case 2:
            func_L01_00427EF0(moby);
            moby_set_state(moby, 5, -1);
            break;
        }
    }
}
