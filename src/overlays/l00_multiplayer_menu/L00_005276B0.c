/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern void func_0011A518(void *, s32, s32);
extern s32 func_0051A6E8(s32 arg0);
extern s32 func_0051B498();
extern s32 func_0051B4A8();
extern void func_L00_00519490(void *, s32);
extern void func_L00_00519578(void *arg0, s32 arg1, u32 arg2);
extern void func_L00_005195A8(void *arg0, s32 arg1, s32 *arg2);
extern void *func_L00_0051A740(void);
extern void func_L00_0051A7B8(void *);

// Sends arg2 bytes of arg1 in blocks through two streams, then frees both
void func_L00_005276B0(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 sp0[16];
    u8 sp10[32];
    s32 sp30;
    u8 c;
    s32 n;
    s32 sp40;
    void *s3;
    void *s0;
    s32 s5;
    s32 s2;
    s32 i;

    c = 0x41;
    s3 = func_L00_0051A740();
    n = 0;
    s0 = func_L00_0051A740();
    func_L00_00519490(s3, func_0051B498());
    func_L00_00519490(s0, func_0051B4A8());
    s5 = func_0051A6E8((s32)s3);
    sp40 = func_0051A6E8((s32)s0);
    for (s2 = 0; s2 < arg2; s2 += s5) {
        n++;
        for (i = 0; i < n; i++) {
            sp0[i] = c;
        }
        c++;
        func_L00_00519490(s0, 0);
        func_L00_00519578(s0, sp0, n);
        func_L00_00519578(s0, *(u8 **)(arg0 + 0xB0) + 0x14, *(u32 *)(*(u8 **)(arg0 + 0xB0) + 0x10));
        func_L00_00519578(s0, *(u8 **)(arg0 + 0x54) + 0x44, 0x20);
        func_L00_00519578(s0, *(u8 **)(arg0 + 0x54) + 0x64, 0x20);
        func_L00_005195A8(s0, sp10, &sp30);
        func_L00_00519490(s3, 0);
        func_L00_00519578(s3, *(u8 **)(arg0 + 0xB0) + 0x14, *(u32 *)(*(u8 **)(arg0 + 0xB0) + 0x10));
        func_L00_00519578(s3, sp10, sp40);
        if (arg2 < s2 + s5) {
            func_L00_005195A8(s3, sp10, &sp30);
            func_0011A370(arg1, sp10, arg2 - s2);
        } else {
            func_L00_005195A8(s3, arg1, &sp30);
        }
        arg1 += s5;
    }
    func_0011A518(sp10, 0, sp40);
    func_L00_0051A7B8(s3);
    func_L00_0051A7B8(s0);
}
