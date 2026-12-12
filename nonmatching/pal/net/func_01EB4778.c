/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 24/532 (16 words differ).
 * First differing words at +0x24, +0x2C, +0x50, +0xE4.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_01EB4778 nonmatching/pal/net/func_01EB4778.c --diff
 */
#include "common.h"

extern void func_01EAE360(s32 arg0, s32 arg1, s32 arg2);
extern void func_01EAE4F0(s32 arg0, u8 *arg1, s32 arg2);
extern u32 func_01EAE798(s32 a, s32 b, u8 *src, u8 *dst, u32 len);
extern s32 func_01EB2EE0(s32 arg0);
extern void func_01EB30C8(const void *a,s32 b,void *c,s32 d);
extern void func_01EB4990(u8 *arg0, u8 *arg1);
extern void func_01EB4A28(void *arg0, void *arg1);

typedef struct { u8 pad[0x18]; s32 f18, f1C; } Peer;

typedef struct Type1 {
    u8 pad0[0x18];
    s32 f18;
    u8 *f1C;
    u8 *f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
} Type1;

s32 func_01EB4778(Type1 *s1, Peer *arg1, u32 arg2, u8 *arg3, s32 arg4)
{
    s32 s5;
    s32 ret;
    s32 sp100;
    u32 a1;
    u32 v1;
    u8 buf0[0x40];
    u8 buf1[0xC0];

    s32 state;
    s5 = 0;
    sp100 = 0;
    ret = -1;
    if (s1 != NULL) {
        switch (arg2 & 0xE0000000) {
        case 0xE0000000:
            func_01EAE798((s32)s1->f1C, (s32)s1->f20, arg3, arg3, arg4);
            break;
        case 0x80000000:
            func_01EB4A28(buf0, buf1);
            func_01EAE798((s32)buf0, (s32)buf1, arg3, arg3, arg4);
            break;
        case 0x60000000:
            if (arg1 != NULL && func_01EB2EE0(arg1->f1C) == 0) {
                func_01EAE360(arg1->f18, arg1->f1C, arg2);
                state = arg1->f18;
                goto process;
            } else {
                s5 = -1;
            }
            break;
        case 0x20000000:
            if (func_01EB2EE0(s1->f2C) == 0) {
                func_01EAE360(s1->f28, s1->f2C, arg2);
                state = s1->f28;
process:
                func_01EAE4F0(state, arg3, arg4);
            } else {
                s5 = -1;
            }
            break;
        case 0:
            break;
        case 0x40000000:
        default:
            s5 = -1;
            break;
        }
        if (arg4 != 0 && s5 == 0) {
            func_01EB30C8(arg3, arg4, &sp100, 4);
            v1 = ((u32)sp100 & 0x1FFFFFFF) | (arg2 & 0xE0000000);
            sp100 = v1;
            if (arg2 != v1) {
                a1 = arg2 & 0xE0000000;
                if (a1 == 0xE0000000) {
                    func_01EB4990(arg3, s1->f1C);
                    func_01EB30C8(arg3, arg4, &sp100, 4);
                    v1 = ((u32)sp100 & 0x1FFFFFFF) | (arg2 & 0xE0000000);
                    sp100 = v1;
                }
            }
            if ((arg2 ^ v1) != 0) {
                s5 = -2;
            }
        }
        ret = s5;
    }
    return ret;
}
