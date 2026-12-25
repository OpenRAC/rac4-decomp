#include "common.h"
#include "names/pal/game.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x290];
    Moby *f290;
} MobyVars;

struct Moby {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[2];
    u8 f23;
    u8 pad24[0x10];
    u16 flags;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0x30];
    s32 f98;
    u8 pad9C[4];
    u8 fA0[0xC];
    MobyVars *vars;
    u8 padB0[0xC];
    s16 fBC;
};

extern Moby *D_003367B8[];

extern s32 func_L01_00457908(Moby *moby);
extern s32 func_L01_00457CC0(Moby *moby);
extern s32 func_00480F40(Moby *moby);
extern s32 func_L01_00458120(Moby *player, Moby *moby, s32 arg2);
extern s32 func_004E2118(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void func_L01_00591C70(Moby *moby, s8 arg1);
extern void moby_delete(Moby *moby);
extern void func_L01_00457E98(Moby *moby);
extern void moby_motion_update(Moby *moby);
extern void func_L01_00598028(Moby *moby, f32, f32, f32);

/* Returns early if func_L01_00457908 is nonzero. State 2: switches the moby on or off (byte 0x67) depending on
 * whether a player slot passes func_L01_00458120. State 4 with byte 0x23 zero: calls `moby_delete` on the linked moby
 * and itself, clears 0x98, sets bit 2 of both flag fields and returns.
 * Otherwise calls func_L01_00457E98, `moby_motion_update` and func_L01_00598028(moby, 32.0f, -1.0f, 0.0f). */
void func_L01_00457770(Moby *moby)
{
    MobyVars *vars = moby->vars;
    Moby *player;
    Moby *found;
    s32 i;

    if (func_L01_00457908(moby) != 0) {
        return;
    }
    func_L01_00457CC0(moby);
    switch (moby->state) {
    case 2:
        func_00480F40(moby);
        found = NULL;
        for (i = 0, player = D_003367B8[0]; i < 10; player = D_003367B8[++i]) {
            if (player != NULL && func_L01_00458120(player, moby, 0) != 0) {
                found = player;
            }
        }
        if (moby->f67 == 0 && found != NULL) {
            func_004E2118(2, 0, (s32)moby, (s32)found->fA0, moby->fBC);
            func_L01_00591C70(moby, 1);
        } else if (moby->f67 == 1 && found == NULL) {
            func_L01_00591C70(moby, 0);
        }
        break;
    case 4:
        func_00480F40(moby);
        if (moby->f23 == 0) {
            moby_delete(vars->f290);
            moby_delete(moby);
            moby->f98 = 0;
            vars->f290->flags |= 2;
            moby->flags |= 2;
            return;
        }
        break;
    }
    func_L01_00457E98(moby);
    moby_motion_update(moby);
    func_L01_00598028(moby, 32.0f, -1.0f, 0.0f);
}
