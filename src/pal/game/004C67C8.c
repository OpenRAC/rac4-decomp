/* cflags: @divpad -ffast-math */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0xAB4 - 0x14];
    u8 fAB4[0xB30 - 0xAB4];
} Type1;

extern Type1 D_0030B9D8[];
extern s32 D_002218C8;
extern s32 func_00505B20(void);
extern void func_004C7240(void);
extern s32 func_00453CE8(s32 *);
extern void func_005014B0(s32 *a0);
extern s32 func_0044B728(f32);
extern s32 func_00505410(u32 id, f32 amount);
extern void func_004C6FE0(void);
extern s32 func_004A2468(void *);
extern void func_004C7BF8(void);
extern void func_004C5FC8(void);

static inline f32 unit_ratio(f32 x, f32 start, f32 length)
{
    f32 v = (x - start) / length;
    v = v > 1.0f ? 1.0f : v;
    v = v < 0.0f ? 0.0f : v;
    return v;
}

/* Per-frame update of the current player's entry in D_0030B9D8 (stride 0xB30). State 0 moves to 1, state 1
   calls func_004C7240, state 2 calls func_00453CE8 on the timer at +8: if it returns nonzero,
   func_005014B0(descriptor); otherwise func_0044B728(0.05f) and func_00505410 on D_002218C8 with
   (timer - 10) / 20 clamped to [0, 1]. Then the flag bits at +0x10 select updates, and the list at +0xAB4 is run. */
void func_004C67C8(s32 *descriptor)
{
    s32 idx = func_00505B20();
    Type1 *p = &D_0030B9D8[idx];

    switch (p->f0) {
    case 0:
        p->f0 = 1;
        break;
    case 1:
        func_004C7240();
        break;
    case 2:
        if (func_00453CE8(&p->f8)) {
            func_005014B0(descriptor);
        } else {
            func_0044B728(0.05f);
            func_00505410(D_002218C8, unit_ratio(p->f8, 10.0f, 20.0f));
        }
        break;
    }
    if (D_0030B9D8[idx].f10 & 4)
        func_004C6FE0();
    func_004A2468(p->fAB4);
    if (D_0030B9D8[idx].f10 & 2)
        func_004C7BF8();
    if (D_0030B9D8[idx].f10 & 1)
        func_004C5FC8();
}
