/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u32 sec;
    u32 usec;
} DmeTime;

typedef struct {
    u8 raw[8];
} Time8;

typedef struct {
    u8 pad0[0x18];
    s32 (*f18)(s32, s32, u8 *);
} Cb18;

typedef struct {
    u8 pad0[0x84];
    s32 f84;
} Cfg84;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
} Cfg20;

extern Cfg84 *D_00167F40;
extern Cb18 *net_callbacks;
extern Cfg20 *dme_runtime;

extern s32 dme_default_address(DmeTime *);
extern s32 func_01EA8BD0(DmeTime, DmeTime);
extern void dme_peer_connected(u8 *, s32, DmeTime, s32);

/* Handles a hello record: passes the client ID and key to the key store and records the sender's
   address for that client. Returns 0x4C bytes consumed, or -1 without a connection. */
s32 dme_handle_hello(u8 *connection, s32 client, s32 sender, u8 *payload) {
    DmeTime address[2];
    DmeTime local_address;
    s32 port = 0;

    if (connection == 0) {
        return -1;
    }
    *(Time8 *)&address[0] = *(Time8 *)(payload + 4);
    dme_default_address(&local_address);
    if (D_00167F40 != 0) {
        port = D_00167F40->f84;
    }
    if (func_01EA8BD0(address[0], local_address) == 0 || payload[1] != *(u32 *)(connection + 0x404)) {
        if (net_callbacks != 0) {
            if (*(s32 *)(connection + 0x468) == 2) {
                net_callbacks->f18(-1, payload[1], payload + 0xC);
            } else {
                s32 id = *(s32 *)(connection + 0x470);
                net_callbacks->f18(id & 0x7FFFFFFF, payload[1], payload + 0xC);
            }
        }
    }
    dme_peer_connected(connection, payload[1], address[0], dme_runtime->f20 != 0 ? dme_runtime->f20 : port);
    return 0x4C;
}
