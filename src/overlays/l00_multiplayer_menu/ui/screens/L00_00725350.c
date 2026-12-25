/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ui/screens/L00_007294C0.c at 85133d8c51d323f619893ba19fe17d02fe3edb9a. */
#include "common.h"
#include "names/level_00.h"

extern s32 func_L00_007766E8(u8 *st, s32 arg1);
extern u8 *func_L00_00776940(u8 *arg0, s32 arg1);
extern u8 *mp_session;

typedef struct Type1 Type1;

typedef struct {
    u8 pad00[0xA8];
    s32 (*fA8)(Type1 *);
} Type2;

struct Type1 {
    u8 pad00[0x58];
    Type2 *f58;
};

typedef struct {
    u8 pad00[0xBC];
    Type1 *fBC;
    u8 padC0[0x170];
    s32 f230;
    u8 pad234[0x38];
    s32 f26C[0x82];
    s32 f474;
    s32 f478;
} Type3;

/* Refresh the pending menu selection in state 3 and apply nonnegative changes when the profile flag is clear.
   The do/while (0) wrap weights the menu global's references so it takes $s0, as retail
   (docs/agents/levers.md); plain wordings give 30/204 with $s0/$s1 swapped. */
void func_L00_00725350(Type3 *arg0) {
    u8 *base = mp_session;
    u8 *st = *(u8 **)(base + 0x5C);

    if (arg0->f230 == 3) {
        u8 *p3C;
        Type1 *obj = arg0->fBC;
        if (obj->f58->fA8(obj) >= 0) {
            obj = arg0->fBC;
            arg0->f478 = arg0->f26C[obj->f58->fA8(obj)];
        }
        do {
            do {
                do {
                    do {
                        p3C = *(u8 **)(base + 0x3C);
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
        if (p3C[0x3D8] != 0) {
            return;
        }
    } else {
        u8 *p3C = *(u8 **)(base + 0x3C);
        if (p3C[0x3D8] != 0) {
            return;
        }
    }

    {
        s32 selection = arg0->f478;
        if (selection >= 0 && selection != arg0->f474) {
            func_L00_00776940(st, selection);
            func_L00_007766E8(st, arg0->f478);
            arg0->f474 = arg0->f478;
        }
    }
}
