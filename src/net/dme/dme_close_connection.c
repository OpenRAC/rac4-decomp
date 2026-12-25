/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[4]; void (*f4)(s32); } NetOps;
typedef struct {
    char _p0[0x400];
    s32 f400;
    s32 f404;
    s32 f408;
    char _p40C[0x2C];
    s32 f438;
    s32 f43C;
    s32 f440;
    s32 f444;
    s32 f448;
    s32 f44C;
    s32 f450;
    s32 f454;
    s32 f458;
    s32 f45C;
    char _p460[0x14];
    s32 f474;
} Obj_478;
extern NetOps *net_transport_api;
extern void *func_01EA47E8(Obj_478 *, u32);
extern void *libc_memset(void *, s32, s32);
extern void dme_destroy_connection(Obj_478 *);
/* Closes the peer transport of a connection, clears its client records and fields and frees its
   slot. Returns 0. */
s32 dme_close_connection(Obj_478 *connection) {
    u32 i = 0;
    void *client;
    if (connection->f474 != 0) {
        net_transport_api->f4(connection->f474);
        connection->f474 = 0;
    }
    for (; i < 256; i++) {
        client = func_01EA47E8(connection, i);
        if (client != 0) {
            libc_memset(client, 0, 0x2C);
        }
    }
    connection->f404 = 256;
    connection->f408 = 256;
    connection->f458 = -1;
    connection->f454 = 0;
    connection->f400 = 0;
    connection->f438 = 0;
    connection->f43C = 0;
    connection->f440 = 0;
    connection->f444 = 0;
    connection->f448 = 0;
    connection->f44C = 0;
    connection->f450 = 0;
    connection->f45C = 0;
    dme_destroy_connection(connection);
    return 0;
}
