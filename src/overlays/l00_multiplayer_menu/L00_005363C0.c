/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004FA5B0). */
typedef struct { s32 len; void *data; } S_004FA5B0b;
typedef struct { s32 pad0; s32 pad4; s32 flag; S_004FA5B0b *buf; } Type2;
s32 func_L00_00536448(Type2 *);
extern void *func_0011A370(void *, const void *, unsigned int);
s32 func_L00_005363C0(Type2 *p, u8 **out) {
    s32 r;
    S_004FA5B0b *b;
    if (p == 0) {
        return 0;
    }
    if (p->flag != 0) {
        r = func_L00_00536448(p);
        if (r < 0) {
            return r;
        }
    }
    b = p->buf;
    r = b->len;
    if (out != 0) {
        func_0011A370(*out, b->data, r);
        *out += r;
    }
    return r;
}
