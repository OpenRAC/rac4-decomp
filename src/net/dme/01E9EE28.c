/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "net_address.h"

typedef struct { u8 b[8]; } A8;
typedef struct { s32 kind; A8 addr; char _pC[8]; u16 f14; u16 f16; } Src_18;
/* Unpacks an address record into its type, 8-byte binary address and ports, converting types 1
   to 3 to binary. Returns 0, or 0x17 on a null argument or unknown type. */
s32 func_01E9EE28(Src_18 *record, s32 *kind, A8 *address, u16 *a, u16 *second_port) {
    s32 r = 0;
    s32 k;
    u16 port;
    A8 t;
    if (record == 0) {
        return 0x17;
    }
    if (kind == 0) {
        return 0x17;
    }
    if (address == 0) {
        return 0x17;
    }
    if (a == 0) {
        return 0x17;
    }
    if (second_port == 0) {
        return 0x17;
    }
    k = record->kind;
    port = record->f14;
    *kind = k;
    *a = port;
    *second_port = 0;
    switch (k) {
    case 1:
    case 2:
    case 3:
        func_01EA8C68(&t, &record->addr);
        *address = t;
        break;
    case 4:
    case 5:
        *address = record->addr;
        break;
    case 6:
    case 7:
        *address = record->addr;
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
