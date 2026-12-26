/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

/* Gathers the addresses and ports of two source entries and passes them to the filter callback. */

typedef struct { u8 b[8]; } BinaryAddress;
typedef struct { s32 kind; BinaryAddress addr; char _pC[8]; u16 port; u16 second_port; } Src_18;

typedef struct {
    s32 version;
    Src_18 entries[2];
} Source;

typedef struct {
    s32 f0;
    s32 error_code;
} Result;

typedef struct {
    BinaryAddress addr0;
    BinaryAddress addr1;
    s32 port0;
    s32 port1;
    s32 port2;
} Info;

typedef struct {
    char _p0[0x474];
    s32 transport_session;
} Obj;

typedef struct {
    char _p0[0x30];
    s32 (*f30)(s32, Info *);
} Filter;

extern void libc_memset(void *, s32, s32);
extern s32 dme_address_get_binary(Src_18 *p, s32 *kind, BinaryAddress *dst, u16 *a, u16 *b);
extern s32 dme_peer_transport_initialized;
extern Filter *net_transport_api_pal;

/* Gives the two addresses and ports of the source entries to the peer session of the connection,
   probably to add a peer. Returns 0, 0x17 without input, 0x1A when the peer transport is not
   running or 0x25 on failure. */
s32 func_01EA3968__pal(Obj *connection, Source *source, Result *result) {
    Info info;
    BinaryAddress addr;
    u16 a;
    u16 b;
    s32 kind;
    Src_18 *entry;
    u32 i;

    if (result == 0) {
        return 0x17;
    }
    result->error_code = 0x1E;
    result->f0 = 1;
    if (source == 0) {
        result->error_code = 0x17;
        return 0x17;
    }
    if (source->version == 0) {
        result->error_code = 0x26;
        return 0x26;
    }
    if (dme_peer_transport_initialized == 0) {
        result->error_code = 0x1A;
        return 0x1A;
    }
    libc_memset(&info, 0, sizeof(info));
    entry = source->entries;
    for (i = 0; i < 2; i++, entry++) {
        dme_address_get_binary(entry, &kind, &addr, &a, &b);
        switch (kind) {
        case 2:
        case 5:
        case 7:
            info.addr0 = addr;
            info.port0 = a;
            info.port2 = b;
            break;
        case 1:
        case 4:
        case 6:
            info.addr1 = addr;
            info.port1 = a;
            info.port2 = b;
            break;
        case 0:
        case 3:
            break;
        }
    }
    if (net_transport_api_pal->f30(connection->transport_session, &info) != 0) {
        result->error_code = 0x25;
    } else {
        result->error_code = 0;
    }
    return result->error_code;
}
