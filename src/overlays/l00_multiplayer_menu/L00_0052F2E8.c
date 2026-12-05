/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_00536A58(s32, s32);
extern s32 func_L00_00534B88(s32 a, u8 **pp);
extern s32 func_L00_005355D0(s32, void *);
extern void func_L00_00535E08(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 func_L00_00535FB0(s32 arg0, s32 arg1, s32 arg2);

s32 func_L00_0052F2E8(void *arg0, s32 arg1) {
    s32 s0 = 0;
    s32 s2;
    s32 s3 = 0;
    s32 s5 = 0;
    void *s1 = arg0;
    s32 s4 = arg1;

    if (s1 == 0) {
        return 0;
    }
    s2 = 0;
    for (;;) {
        if (s3 != 0) {
            s5 = func_L00_00535FB0(1, s0, 0x10);
            if (s4 == 0) {
                return s5;
            }
            s2 = s4;
            func_L00_00535E08((u8 **)s2, 1, s0, 0x10, 0);
        }
        s0 += func_L00_005355D0(*(s32 *)((u8 *)s1 + 0), (void *)s2);
        if (*(u64 *)((u8 *)s1 + 0) & 0xFFFFFFFF00000000ULL) {
            s0 += func_L00_00534B88(*(s16 *)((u8 *)s1 + 4), (u8 **)s2);
        }
        s3++;
        s0 += func_00536A58(*(s32 *)((u8 *)s1 + 8), s2);
        if (s3 != 1) {
            return s5;
        }
    }
}
