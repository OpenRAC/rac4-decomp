/* cflags: @divpad -ffast-math */
#include "common.h"

typedef struct ScreenState {
    s32 state;
    s32 flags;
    s32 timer;
    u8 unkC[0x4C8 - 0xC];
    u8 list[0x534 - 0x4C8];
} ScreenState;

extern ScreenState D_0030A6F0[];
extern s32 D_00221820;
extern s32 func_00505B20(void);
extern void func_004BB460(void);
extern void func_004BB718(void);
extern s32 func_00453CE8(s32 *);
extern void func_005014B0(s32 *a0);
extern s32 func_0044B728(f32);
extern s32 func_00505410(u32 id, f32 amount);
extern void func_004BD3A0(void);
extern void func_004BDF28(void);
extern s32 func_004A2468(void *);
extern void func_004BBAE8(void);

static inline f32 unit_ratio(f32 x, f32 start, f32 length)
{
    f32 v = (x - start) / length;
    v = v > 1.0f ? 1.0f : v;
    v = v < 0.0f ? 0.0f : v;
    return v;
}

/* Updates the D_0030A6F0 entry indexed by func_00505B20() (stride 0x534). State 0 moves to 1, state 1 runs
   two setup calls, state 2 passes the timer at +8 to func_00453CE8: if nonzero, func_005014B0(descriptor); otherwise
   func_0044B728(0.05f) and func_00505410 on D_00221820 with (timer - 10) / 20 clamped to [0, 1]. Then the
   flag bits at +4 select updates, and the list at +0x4C8 is run. */
void func_004BC100(s32 *descriptor)
{
    ScreenState *p = &D_0030A6F0[func_00505B20()];

    switch (p->state) {
    case 0:
        p->state = 1;
        break;
    case 1:
        func_004BB460();
        func_004BB718();
        break;
    case 2:
        if (func_00453CE8(&p->timer)) {
            func_005014B0(descriptor);
        } else {
            func_0044B728(0.05f);
            func_00505410(D_00221820, unit_ratio(p->timer, 10.0f, 20.0f));
        }
        break;
    }
    if (p->flags & 2)
        func_004BD3A0();
    if (p->flags & 1)
        func_004BDF28();
    func_004A2468(p->list);
    if (p->flags & 4)
        func_004BBAE8();
}
