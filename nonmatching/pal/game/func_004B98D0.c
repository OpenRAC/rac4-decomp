/* cflags: -fno-gcse */
/* Not matching yet: BYTES 1/200 (1 word differs).
 * At +0x30 the state-address ADDU has its two source registers reversed.
 * Reproduce with python3 tools/check_func.py --version pal func_004B98D0 nonmatching/pal/game/func_004B98D0.c --diff
 */
#include "common.h"

typedef struct {
    s32 phase;
    s32 selected;
    s32 first;
    s32 second;
} PalResidentOptionState;

typedef void (*Action)(s32 direction);

typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 first;
    s32 second;
    s32 third;
    Action action;
} PalResidentOption;

extern u8 D_L00_00310060[];
extern PalResidentOption D_L00_004CA688[];
extern s32 D_00221890;
extern s32 func_00506BB8(void);
extern s32 func_004A2798(s32 *, s32);
extern void func_0049CE90(s32, s32, s32, s32);
extern s32 func_005063C0(s32, u32);

/* Draw the active choice and apply the selected tint to its two labels. */
void func_004B98D0(void)
{
    s32 context = func_00506BB8();
    PalResidentOptionState *state = (PalResidentOptionState *)D_L00_00310060;
    s32 selected;

    state += context;
    selected = state->selected;
    func_0049CE90(context, 0, func_004A2798(&D_00221890, D_L00_004CA688[selected].first), 0);
    func_005063C0(func_004A2798(&D_00221890, D_L00_004CA688[selected].second), 0x80D0D0D0);
    func_005063C0(func_004A2798(&D_00221890, D_L00_004CA688[selected].third), 0x80D0D0D0);
}
