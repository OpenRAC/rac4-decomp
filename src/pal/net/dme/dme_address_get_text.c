/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct { u8 b[8]; } BinaryAddress;
typedef struct { u8 b[16]; } TextAddress;
typedef struct { s32 f0; s32 f4; } AddressWords;
typedef struct {
    s32 kind;
    union {
        TextAddress addr16;
        BinaryAddress addr8;
    } u;
    u16 port;
    u16 second_port;
} Addr_18;
extern s32 rt_address_to_string(u8 *out, AddressWords value);

/* Unpacks an address record into its type, 16-byte text address and ports, converting types 4 to
   7 to text. Returns 0, or 0x17 on a null argument, a buffer under 16 bytes or an unknown type. */
s32 dme_address_get_text(Addr_18 *record, s32 *kind, TextAddress *address, u32 size, u16 *port, u16 *second_port) {
    s32 r = 0;
    s32 k;
    union { BinaryAddress bytes; AddressWords value; } t;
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
    *port = record->port;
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
        rt_address_to_string(address->b, t.value);
        break;
    case 6:
    case 7:
        t.bytes = record->u.addr8;
        rt_address_to_string(address->b, t.value);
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
