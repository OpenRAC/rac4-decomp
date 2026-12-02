/* cflags: @ee296 -O2 -G8 */
/* Not matching yet. SIZE ours 196 / disc 200.
 * Reproduce with
 * python tools/check_func.py --version pal func_004B98D0 nonmatching/pal/game/func_004B98D0.c --diff
 */
#include "common.h"

typedef struct {
    s32 phase;
    s32 selected;
    s32 first;
    s32 second;
} State;

typedef void (*Action)(s32 direction);

typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 first;
    s32 second;
    s32 third;
    Action action;
} UiChoice;

extern u8 D_0030A260[];
extern UiChoice D_003D93E8[];
extern s32 D_00221890;
extern s32 func_00506BB8(void);
extern s32 func_004A2798(s32 *, s32);
extern void func_0049CE90(s32, s32, s32, s32);
extern s32 func_005063C0(s32, u32);

void func_004B98D0(void)
{
    s32 context = func_00506BB8();
    const State *state = (const State *)((u32)D_0030A260 + (u32)context * sizeof(State));
    u32 choiceOffset = (u32)state->selected * sizeof(UiChoice);
    s32 handle;

    handle = func_004A2798(&D_00221890, ((const UiChoice *)((const u8 *)D_003D93E8 + choiceOffset))->first);
    func_0049CE90(context, 0, handle, 0);
    func_005063C0(func_004A2798(&D_00221890, ((const UiChoice *)((const u8 *)D_003D93E8 + choiceOffset))->second), 0x80D0D0D0);
    func_005063C0(func_004A2798(&D_00221890, ((const UiChoice *)((const u8 *)D_003D93E8 + choiceOffset))->third), 0x80D0D0D0);
}
