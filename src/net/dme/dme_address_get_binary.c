/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "net_address.h"
#include "names/net.h"

typedef struct { u8 b[8]; } BinaryAddress;
typedef struct { s32 kind; BinaryAddress addr; char _pC[8]; u16 port; u16 second_port; } Src_18;
/* Unpacks an address record into its type, 8-byte binary address and ports, converting types 1
   to 3 to binary. Returns 0, or 0x17 on a null argument or unknown type. */
s32 dme_address_get_binary(Src_18 *record, s32 *kind, BinaryAddress *address, u16 *a, u16 *second_port) {
    s32 r = 0;
    s32 k;
    u16 port;
    BinaryAddress t;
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
    port = record->port;
    *kind = k;
    *a = port;
    *second_port = 0;
    switch (k) {
    case 1:
    case 2:
    case 3:
        rt_address_parse(&t, &record->addr);
        *address = t;
        break;
    case 4:
    case 5:
        *address = record->addr;
        break;
    case 6:
    case 7:
        *address = record->addr;
        *second_port = record->second_port;
        break;
    case 0:
    case 8:
    default:
        r = 0x17;
        break;
    }
    return r;
}
