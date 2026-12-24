#include "common.h"
#include "vu0.h"

extern void func_L05_004D11C8(void *);
extern void func_00473A88(u8 *, s32, s32);
extern s32 func_L05_004D09C8(u8 *moby, s32 index, vu0_q *start, vu0_q *end, f32 *scale);
extern void func_L05_004D07D0(u8 *, vu0_q, vu0_q, f32);
extern void func_L00_00680460(u8 *, vu0_q, vu0_q, f32);
extern void func_L05_004D0AE8(void *);
extern void func_004493E8(void *, void (*)(void *), void *);
extern s32 D_0022289C;

/* Initialise the object once, then process valid endpoint pairs and queue the draw callback. */
void func_L05_004D06D8(u8 *moby)
{
    s32 state = moby[0x20];
    s32 i;
    vu0_q start;
    vu0_q end;
    f32 scale;

    switch (state) {
    case 0:
        func_L05_004D11C8(moby);
        func_00473A88(moby, 1, -1);
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            if (func_L05_004D09C8(moby, i, &start, &end, &scale)) {
                func_L05_004D07D0(moby, start, end, scale);
                func_L00_00680460(moby, start, end, scale);
            }
        }
        func_004493E8(&D_0022289C, func_L05_004D0AE8, moby);
        break;
    case 2:
        break;
    }
}
