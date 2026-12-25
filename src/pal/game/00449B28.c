/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"

extern s32 D_002212CC;
extern u32 *D_00221F20;
extern u64 D_001713C0[];
extern s32 D_00172048[];
extern void func_004E8758(s32);
extern s32 func_00138D70(s32);
extern void func_004E8560(void);
extern void func_004E17B8(void);
extern void func_00459C48(void);
extern void func_00459CE0(s32);
extern void func_00459EF8(void);
extern void func_004E88B8(s32, u64, s32);
extern void func_004E8630(void);
extern void func_004E85B0(void);

/* Fades the picture out over a number of frames; with a flag the six sound levels are turned down with it. */
void func_00449B28(s32 count, s32 flag)
{
    s32 step;
    s32 i;
    s32 j;

    func_004E8758(1);
    func_00138D70(0);
    D_002212CC++;
    func_004E8560();
    step = 0x400 / count;
    for (i = count - 1; i >= 0; i--) {
        if (flag != 0) {
            for (j = 0; j < 6; j++) {
                s32 level = D_00172048[j] - step;

                D_00172048[j] = level < 0 ? 0 : level;
            }
            func_004E17B8();
        }
        func_00459C48();
        func_00459CE0(1);
        func_00459EF8();
        func_004E88B8(0x42, 0x8000000044, 0);
        func_004E88B8(1, (u64)(0x80 - (i << 7) / (i + 1)) << 24, 0);
        D_00221F20[0] = 0x30000014;
        D_00221F20[1] = (u32)D_001713C0;
        D_00221F20[2] = 0;
        D_00221F20[3] = 0x50000014;
        D_00221F20 += 4;
        func_004E8758(1);
        func_00138D70(0);
        D_002212CC++;
        if (i == 0) {
            func_00459C48();
            func_00459CE0(1);
        }
        func_004E8630();
        func_004E85B0();
    }
    func_004E8758(1);
    func_00138D70(0);
    D_002212CC++;
    func_004E8560();
}
