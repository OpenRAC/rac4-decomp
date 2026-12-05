/* Not matching yet: BYTES 223/348 (tools/try_func.py func_01F0682C --diff). Not part of the build. */
#include "common.h"

extern s32 D_0016E650;
extern char D_0019E360[];
extern char D_0019E370[];

extern s8 *func_0011A700(void *, s32);
extern s32 func_0011AB04(u8 *);
extern s32 func_01EEDE74(u8 *buf, s32 size, s32 fmt, ...);
extern void func_01F0C090(char *arg0, s32 arg1);

u32 func_01F0682C(s8 *arg0, s8 *arg1, u32 arg2) {
    u32 len;
    u32 count;
    u32 i;
    u8 c;

    if ((arg0 == NULL) || (arg1 == NULL)) {
        func_01F0C090(D_0019E360, 0x35);
    }
    count = 0;
    len = func_0011AB04(arg0);
    if (len >= arg2) {
        func_01F0C090(D_0019E360, 0x3B);
    }
    for (i = 0; (count < arg2) && (i < len) && (arg0[i] != 0); i++) {
        c = (u8) arg0[i];
        if (func_0011A700(D_0016E650, arg0[i]) != 0) {
            count += func_01EEDE74((u8 *)(arg1 + count), arg2 - count,
                                   D_0019E370, (s8) c);
        } else {
            arg1[count] = c;
            count += 1;
        }
        if (count >= arg2) {
            func_01F0C090(D_0019E360, 0x4A);
        }
    }
    arg1[count] = 0;
    return count;
}
/* cflags: -O2 -G8 -mno-split-addresses */
