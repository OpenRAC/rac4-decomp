/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern s32 func_0011A8A0(void *, const u8 *);
extern void func_01EE5FB8(s32 a, void *b, s32 *out);
extern s32 func_01EF308C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void func_01F075F4(char *arg0);
extern void func_01F0760C(void *arg0, s32 arg1);
extern s32 func_01F07648(s32 a0, s32 a1);
extern void func_01F0766C(u8 *a0, s32 a1);
extern void func_01F07698(u8 *a0, u16 a1, u16 a2);
extern void func_01F076AC(void *arg0, s32 arg1);
extern void func_01EF8238();
extern s32 D_0019D090[];
extern s32 D_0019D098[];
extern s32 D_0019D0A0[];
extern s32 D_0019D0A8[];
extern s32 D_0019D0B0[];
extern s32 D_0019D0B8[];
extern s32 D_0019D0C8[];

// Reads the settings for arg1 into a 0x268-byte record, checks them, and reports the result through arg4.
void func_01EF80D0(s32 arg0, s32 arg1, s32 arg2, void *arg3, s32 *arg4) {
    s32 sp[6];
    s32 sp20[154];
    s32 var_v0;
    s32 t;

    sp[0] = 0;
    sp[1] = 0;
    sp[2] = 0;
    sp[3] = 0;
    func_01F075F4(sp20);
    func_0011A518(sp20, 0, 0x268);
    func_01EF308C(arg1, D_0019D090, &sp[4]);
    func_01EF308C(arg1, D_0019D098, &sp[2]);
    func_01EF308C(arg1, D_0019D0A0, &sp[3]);
    func_01EF339C(arg1, D_0019D0A8, &sp[1]);
    if (func_0011A8A0((void *)sp[1], D_0019D0B0) != 0) {
        func_01EF339C(arg1, D_0019D0B8, &sp[0]);
        func_01F07698(sp20, sp[2], sp[3]);
        func_01F07648(sp20, sp[1]);
        func_01F0766C(sp20, func_01EF8238);
        func_01F076AC(sp20, sp[4]);
        func_01EE5FB8(*(s32 *)((u8 *)arg3 + 0x14), sp20, &sp[5]);
        var_v0 = func_0011A8A0(D_0019D0C8, sp[0]);
        t = sp[5];
        if (var_v0 == 0) {
            arg4[1] = t;
            arg4[0] = 1;
        } else {
            arg4[1] = t;
            arg4[0] = 2;
        }
    }
    func_01F0760C(sp20, 2);
}
