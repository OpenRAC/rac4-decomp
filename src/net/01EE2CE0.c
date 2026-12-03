/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EE1758();
extern s32 func_0011A2DC();
extern void func_0011EAA0(char *file, s32 line, char *expr);
extern s32 func_01EAE830(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_01EE1550(void *, u8);
extern char D_0019A9A0[];
extern char D_0019AC88[];
extern char D_0019ACA0[];
extern char D_0019ACB8[];
extern char D_0019ACD0[];
extern char D_0019ACE8[];
extern char D_0019AD00[];
typedef struct { u8 b[0x100]; } Blk1;

/* Checks two records, copies the 0x100-byte window that follows arg0's record to a stack buffer, finds the end of that buffer, validates the record after it and calls func_0011A2DC; returns 0 or -1, or 1 when an early check fails. */
s32 func_01EE2CE0(u8 *arg0, u8 *arg1) {
    u8 buf[0x100];
    s32 a3;
    s32 s1;
    s32 s2;
    s32 r;
    u8 *s0;

    s2 = 0x100;
    if (func_01EE1758(arg0 + 0xB8, arg1 + 0x68) != 0 || (a3 = *(s32 *)(arg1 + 0x20)) == 0 || !(arg1[0x207] & 1)) {
        return 1;
    }

    *(Blk1 *)buf = *(Blk1 *)(arg0 + 0x208);

    s1 = 2;
    func_01EAE830((s32)arg1 - a3 + 0x208, a3, *(s32 *)(arg1 + 0x24), (s32)buf - a3 + 0x100, a3);
    while (buf[s1] != 0xFF) {
        s1 += 1;
    }
    while (buf[s1] == 0xFF) {
        s1 += 1;
    }
    s0 = buf + s1;
    if (buf[s1] != 0) {
        func_0011EAA0(D_0019A9A0, 0x5C3, D_0019AC88);
    }
    r = func_01EE1550(s0 + 7, buf[s1 + 6]);
    if (r == 0) {
        func_0011EAA0(D_0019A9A0, 0x5C5, D_0019ACA0);
    }

    switch (*(u32 *)(arg0 + 0x18)) {
    case 1:
        if (r != 0x48) {
            func_0011EAA0(D_0019A9A0, 0x5CC, D_0019ACB8);
        }
        s2 = 0x10;
        break;
    case 2:
        if (r != 0x49) {
            func_0011EAA0(D_0019A9A0, 0x5D0, D_0019ACD0);
        }
        s2 = 0x10;
        break;
    case 3:
        if (r != 0x4A) {
            func_0011EAA0(D_0019A9A0, 0x5D4, D_0019ACE8);
        }
        s2 = 0x10;
        break;
    case 4:
        if (r != 0x4B) {
            func_0011EAA0(D_0019A9A0, 0x5D8, D_0019AD00);
        }
        s2 = 0x14;
        break;
    default:
        break;
    }

    r = func_0011A2DC((s32)(arg0 - s2) + 0x68, ((s32)buf - s2) + 0x100, s2);
    return (r == 0) ? 0 : -1;
}
