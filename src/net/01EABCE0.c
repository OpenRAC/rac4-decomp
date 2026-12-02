/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EABC10(s32);
extern void func_01EABCD0(s32 a0);
extern void func_01EABDA0(void *, s32);
extern s32 D_00168BAC[];
extern s32 D_001B2420[];

/* Records a sample in a 100-entry ring and updates the clock. */
s32 func_01EABCE0(u32 a0, s32 a1) {
    s32 sp[2];
    s32 half;
    s32 i;
    s32 cnt;
    s32 *b;

    if (D_00168BAC[0] == 0) {
        return 1;
    }
    half = a0 >> 1;
    b = D_001B2420;
    i = b[0x194 / 4];
    b[i] = half;
    i++;
    cnt = b[0x190 / 4];
    if ((u32)cnt < 0x64) {
        b[0x190 / 4] = cnt + 1;
    }
    func_01EABDA0(sp, a1);
    func_01EABC10((s32)&sp[1]);
    if (sp[0] >= half) {
        func_01EABCD0(a1 + half);
    }
    if (i >= 0x64) {
        i = 0;
    }
    b[0x194 / 4] = i;
    return 0;
}
