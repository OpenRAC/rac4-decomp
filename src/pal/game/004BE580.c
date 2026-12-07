/* cflags: @divpad -ffast-math */
#include "common.h"

extern char D_0030B358[];
extern s32 D_00221860;
extern s32 func_00505B20(void);
extern void func_004BD8E0(void);
extern void func_004BEE68(void);
extern s32 func_00453CE8(s32 *);
extern void func_005014B0(s32 *a0);
extern s32 func_0044B728(f32);
extern s32 func_00505410(u32 id, f32 amount);
extern void func_004BF6A0(void);
extern void func_004BFB88(void);
extern s32 func_004A2468(void *);
extern void func_004C1068(void);

static inline f32 unit_ratio(f32 x, f32 start, f32 length)
{
    f32 v = (x - start) / length;
    v = v > 1.0f ? 1.0f : v;
    v = v < 0.0f ? 0.0f : v;
    return v;
}

/* Per-frame update of the current player's screen state (stride 600). State 0 moves to 1, state 1 runs
   two setup calls, state 2 counts down the timer at +0xC: when it ends, func_005014B0(descriptor); otherwise
   func_0044B728(0.1f) and func_00505410 on D_00221860 with (timer - 20) / 10 clamped to [0, 1]. Then the
   flag bits at +4 select updates, and the list at +0x1EC is run. */
void func_004BE580(s32 *descriptor)
{
    char *p = D_0030B358 + func_00505B20() * 600;

    switch (*(s32 *)p) {
    case 0:
        *(s32 *)p = 1;
        break;
    case 1:
        func_004BD8E0();
        func_004BEE68();
        break;
    case 2:
        if (func_00453CE8((s32 *)(p + 0xC))) {
            func_005014B0(descriptor);
        } else {
            func_0044B728(0.1f);
            func_00505410(D_00221860, unit_ratio(*(s32 *)(p + 0xC), 20.0f, 10.0f));
        }
        break;
    }
    if (*(s32 *)(p + 4) & 2)
        func_004BF6A0();
    if (*(s32 *)(p + 4) & 4)
        func_004BFB88();
    func_004A2468(p + 0x1EC);
    if (*(s32 *)(p + 4) & 1)
        func_004C1068();
}
