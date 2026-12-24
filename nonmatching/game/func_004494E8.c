/* Not matching yet: BYTES 4/504 (tools/try_func.py func_004494E8 --diff). Not part of the build. */
#include "common.h"

extern void func_004E7830(s32);
extern s32 func_00138D70(s32);
extern void func_004E7638(void);
extern void func_004E0858(void);
extern void func_00459430(void);
extern void func_004594C8(s32);
extern void func_004596E0(void);
extern void func_004E7990(s32, u64, s32);
extern void func_004E7708(void);
extern void func_004E7688(void);
extern s32 D_002211CC;
extern u32 *D_00221E20;
extern u64 D_00171340[];
extern s32 D_00171FC8[];

static __inline__ void queue(void *p) {
    D_00221E20[0] = 0x30000014;
    D_00221E20[1] = (u32)p;
    D_00221E20[2] = 0;
    D_00221E20[3] = 0x50000014;
    D_00221E20 = D_00221E20 + 4;
}

/* Fades the screen to black over the given number of frames, then presents one more frame. */
void func_004494E8(s32 frames, s32 fadeSound)
{
    s32 i;
    s32 step;
    s32 j;

    func_004E7830(1);
    func_00138D70(0);
    D_002211CC = D_002211CC + 1;
    func_004E7638();
    step = 1024 / frames;
    for (i = frames - 1; i >= 0; i--) {
        s32 full = 0x80;
        s32 left = i << 7;
        s32 all = i + 1;

        if (fadeSound) {
            s32 none = -1;
            s32 *p = D_00171FC8;
            for (j = 5; j >= 0; j--) {
                s32 v = *p - step;
                *p = v > none ? v : 0;
                p++;
            }
            func_004E0858();
        }
        func_00459430();
        func_004594C8(1);
        func_004596E0();
        func_004E7990(0x42, 0x8000000044UL, 0);
        func_004E7990(1, (u64)(full - left / all) << 24, 0);
        queue(D_00171340);
        func_004E7830(1);
        func_00138D70(0);
        D_002211CC = D_002211CC + 1;
        func_004E7708();
        func_004E7688();
    }
    func_004E7830(1);
    func_00138D70(0);
    D_002211CC = D_002211CC + 1;
    func_004E7638();
    func_00459430();
    func_004594C8(1);
}
