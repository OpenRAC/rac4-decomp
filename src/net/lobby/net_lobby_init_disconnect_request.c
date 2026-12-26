/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 connection_id, f4, f8; } DisconnectRequest;
extern void *libc_memset(void *, s32, u32);
extern s32 net_lobby_connection;
/* Fills a 12-byte record with the current connection id and 1. Returns 0, or -21 for a null
   record. */
s32 net_lobby_init_disconnect_request(DisconnectRequest *record) {
    if (record == 0) {
        return -0x15;
    }
    libc_memset(record, 0, 0xC);
    record->connection_id = net_lobby_connection;
    record->f4 = 1;
    return 0;
}
