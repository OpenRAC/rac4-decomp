#include "common.h"
#include "vu0.h"

typedef struct {
    s32 interval;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad0[0x2318];
    s32 f2318;
    u8 pad231C[0x26E4 - 0x231C];
    s32 f26E4;
} Player;

typedef struct {
    u8 pad0[0x42];
    s16 f42;
} Item;

extern s32 D_0021DDB8[1];
extern Player *D_003660F8[];

extern s32 func_00547AC8(s32);
extern s32 func_00547E00(s32, s32);
extern void func_00547F58(s32, s32, s32);
extern void func_00547FF8(s32, s32, s32);
extern s32 func_00548018(s32);
extern Item *func_00548D28(s32, s32);
extern void func_L00_00652E40(s32, s32);

/* Marks a new state as entered; whether it was new. */
static __inline__ s32 enter_state(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* FAKEMATCH: the disc saves $s0, which holds the absolute value of the interval, with sq. The value is a 32-bit variable,
 * and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L01_004CA450(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Gives or takes ammunition at an interval: a positive one takes from the item a player holds, a negative one gives to
 * every item. At the start each player is told which of the two it is. */
void func_L01_004CA450(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player;
    Player *other;
    s32 i, n, item;

    if (enter_state(moby)) {
        for (i = 0, other = D_003660F8[0]; i < 10; i++, other = D_003660F8[i]) {
            if (other != 0) {
                if (vars->interval > 0) {
                    func_L00_00652E40(i, -1);
                } else {
                    func_L00_00652E40(i, 1);
                }
            }
        }
    }
    for (n = 0, player = D_003660F8[0]; n < 10; n++, player = D_003660F8[n]) {
        if (player != 0) {
            s32 items = player->f26E4;

            for (item = 2; item < 20; item++) {
                if (func_00547AC8(item) && !func_00548018(item)) {
                    if ((vars->interval > 0 && func_00547E00(items, item) && player->f2318 == item) || vars->interval < 0) {
                        s32 interval = abs_asm(vars->interval);
                        s32 step = (s32)((f32)interval * 60.0f) / func_00548D28(item, 0)->f42;

                        if (D_0021DDB8[0] % step == 0) {
                            if (vars->interval > 0) {
                                func_00547FF8(items, item, 1);
                            } else {
                                func_00547F58(items, item, 1);
                            }
                        }
                    }
                }
            }
        }
    }
}
