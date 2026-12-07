/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Ent1 { u8 pad[0x1C]; s32 f1C; } Ent1;
extern s32 func_01EA8F98(s32 *arg0);
extern s32 func_01EA90F0(s32 id);
extern u32 func_01EAE798(s32 a, s32 b, u8 *src, u8 *dst, u32 len);
extern s32 func_01EB2EE0(s32 arg0);
extern Ent1 *func_01EB3028(s32 l, u32 key);
extern void func_01EB30C8(s32 a, s32 b, void *c, s32 d);

/* Validates two ids and a buffer, then fills an entry's buffer and calls the transform. */
s32 func_01EB3A88(s32 a, s32 b, s32 *c, s32 *d, u8 *buf) {
    s32 x;
    Ent1 *e;
    if (buf != 0) {
        if (func_01EA8F98(c) != 0) {
            return -1;
        }
        if (func_01EA8F98(d) == 0) {
            x = func_01EA90F0(a);
            if (x == 0) {
                return -1;
            }
            e = func_01EB3028(x, b);
            if (e == 0) {
                return -1;
            }
            if (func_01EB2EE0(e->f1C) == 0) {
                goto ok;
            }
        }
    }
    return -1;
ok:
    func_01EB30C8(e->f1C, 4, buf, 0x40);
    func_01EAE798((s32)c, (s32)d, buf, buf, 0x40);
    return 0;
}
