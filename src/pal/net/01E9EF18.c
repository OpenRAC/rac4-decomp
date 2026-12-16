/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u8 b[8]; } A8;
typedef struct { u8 b[16]; } A16;
typedef struct { s32 f0; s32 f4; } Type1;
typedef struct {
    s32 kind;
    union {
        A16 addr16;
        A8 addr8;
    } u;
    u16 f14;
    u16 f16;
} Addr_18;
extern s32 func_01EA8C08(u8 *out, Type1 value);

/* Copies the kind, port and address of a network address record into the caller's outputs; 0x17 on bad arguments or kind. */
s32 func_01E9EF18__pal(Addr_18 *p, s32 *kind, A16 *dst, u32 size, u16 *a, u16 *b) {
    s32 r = 0;
    s32 k;
    union { A8 bytes; Type1 value; } t;
    if (p == 0) {
        return 0x17;
    }
    if (kind == 0) {
        return 0x17;
    }
    if (dst == 0) {
        return 0x17;
    }
    if (a == 0) {
        return 0x17;
    }
    if (b == 0) {
        return 0x17;
    }
    if (size < 0x10) {
        return 0x17;
    }
    k = p->kind;
    *kind = k;
    *a = p->f14;
    *b = 0;
    switch (k) {
    case 1:
    case 2:
    case 3:
        *dst = p->u.addr16;
        break;
    case 4:
    case 5:
        t.bytes = p->u.addr8;
        func_01EA8C08(dst->b, t.value);
        break;
    case 6:
    case 7:
        t.bytes = p->u.addr8;
        func_01EA8C08(dst->b, t.value);
        *b = p->f16;
        break;
    case 0:
    case 8:
    default:
        r = 0x17;
        break;
    }
    return r;
}
