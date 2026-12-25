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

/* Unpacks an address record into its type, 16-byte text address and ports, converting types 4 to
   7 to text. Returns 0, or 0x17 on a null argument, a buffer under 16 bytes or an unknown type. */
s32 func_01E9EF18__pal(Addr_18 *record, s32 *kind, A16 *address, u32 size, u16 *port, u16 *second_port) {
    s32 r = 0;
    s32 k;
    union { A8 bytes; Type1 value; } t;
    if (record == 0) {
        return 0x17;
    }
    if (kind == 0) {
        return 0x17;
    }
    if (address == 0) {
        return 0x17;
    }
    if (port == 0) {
        return 0x17;
    }
    if (second_port == 0) {
        return 0x17;
    }
    if (size < 0x10) {
        return 0x17;
    }
    k = record->kind;
    *kind = k;
    *port = record->f14;
    *second_port = 0;
    switch (k) {
    case 1:
    case 2:
    case 3:
        *address = record->u.addr16;
        break;
    case 4:
    case 5:
        t.bytes = record->u.addr8;
        func_01EA8C08(address->b, t.value);
        break;
    case 6:
    case 7:
        t.bytes = record->u.addr8;
        func_01EA8C08(address->b, t.value);
        *second_port = record->f16;
        break;
    case 0:
    case 8:
    default:
        r = 0x17;
        break;
    }
    return r;
}
