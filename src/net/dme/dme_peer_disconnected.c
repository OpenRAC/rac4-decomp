/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern void dme_reset_client(void *, u32);
extern s32 dme_count_clients(s32 *arg0, void **arg1);
extern s32 dme_get_client(s32 *table, u32 index);
extern void *dme_stream_api[];
extern void *net_object_context[];
typedef struct { NetAddressWords v; } U64U;

/* Handles a client leaving: updates the pending count and status callback, notifies the
   application, clears the entry and lets the session interface choose what follows. Returns 0,
   or 0x17 for a bad index or null connection. */
s32 dme_peer_disconnected(void *connection, u32 client) {
    s32 entry;
    void *local_client;
    void **s0;
    s32 blk0[4];
    s64 sp10[2];
    s32 blk20[8];
    u16 sp40;
    s32 sp44;
    s32 sp48;
    s32 sp4C;
    u32 v1;
    s32 pending;
    s32 ret;
    s32 k;
    s32 v;

    if (client >= 0x100U) {
        return 0x17;
    }
    if (connection == NULL) {
        return 0x17;
    }
    {
        entry = dme_get_client((s32 *)connection, client);
        local_client = *(void **)((u8 *)connection + 0x400);
        if (entry == 0) {
            pending = *(s32 *)((u8 *)connection + 0x45C);
            if (pending != 0) {
                pending -= 1;
                *(s32 *)((u8 *)connection + 0x45C) = pending;
                if (pending == 0) {
                    sp44 = 0;
                    dme_count_clients(&sp44, (void **)connection);
                    v1 = *(u32 *)((u8 *)connection + 0x450);
                    if (!(v1 & 1) && *(s32 *)((u8 *)connection + 0x4A8) == 0) {
                        *(u32 *)((u8 *)connection + 0x450) = v1 | 1;
                        *(s32 *)((u8 *)connection + 0x4A8) = 1;
                        if (*(void **)((u8 *)connection + 0x448) != NULL) {
                            libc_memset(blk0, 0, 0x10);
                            k = *(s32 *)((u8 *)connection + 0x450);
                            blk0[3] = *(s32 *)((u8 *)connection + 0x44C);
                            blk0[1] = k;
                            blk0[0] = (s32)connection;
                            blk0[2] = 0;
                            ((void (*)(void *))*(s32 *)((u8 *)connection + 0x448))(blk0);
                        }
                    }
                    s0 = dme_stream_api;
                    if (s0[0] != NULL && ((s32 (*)(void *))*(void **)((u8 *)s0[0] + 0x18))(connection) != 0 &&
                        *(s32 *)((u8 *)connection + 0x468) != 2) {
                        v = sp44;
                        goto tail;
                    }
                }
            }
        } else if (*(s32 *)((u8 *)entry + 0x20) != 0) {
            if (net_object_context[0] != NULL) {
                ((void (*)(void *, u32))*(void **)((u8 *)net_object_context[0] + 0x8))(connection, client);
            }
            if (*(s32 *)((u8 *)local_client + 0x20) != 0 && *(void **)((u8 *)connection + 0x440) != NULL) {
                rt_address_format((u8 *)&sp10[0], ((U64U *)entry)->v);
                libc_memset(blk20, 0, 0x18);
                k = *(s32 *)((u8 *)entry + 0xC);
                blk20[2] = (s32)&sp10[0];
                blk20[5] = *(s32 *)((u8 *)connection + 0x444);
                blk20[3] = k;
                blk20[0] = (s32)connection;
                blk20[1] = client;
                ((void (*)(void *))*(s32 *)((u8 *)connection + 0x440))(blk20);
            }
            dme_reset_client(connection, client);
            s0 = dme_stream_api;
            if (s0[0] != NULL && ((s32 (*)(void *))*(void **)((u8 *)s0[0] + 0x18))(connection) != 0) {
                sp48 = 0;
                dme_count_clients(&sp48, (void **)connection);
                ((void (*)(void *, u16 *))*(void **)((u8 *)s0[0] + 0x24))(connection, &sp40);
                if (sp48 == 1 && *(s32 *)((u8 *)connection + 0x45C) == 0 && sp40 == 0xFFFE) {
                    ((void (*)(void *, s32))*(void **)((u8 *)s0[0] + 0xC))(connection, *(s32 *)((u8 *)connection + 0x404));
                }
            }
        } else {
            pending = *(s32 *)((u8 *)connection + 0x45C);
            if (pending != 0) {
                pending -= 1;
                *(s32 *)((u8 *)connection + 0x45C) = pending;
                if (pending == 0) {
                    sp4C = 0;
                    dme_count_clients(&sp4C, (void **)connection);
                    v1 = *(u32 *)((u8 *)connection + 0x450);
                    if (!(v1 & 1) && *(s32 *)((u8 *)connection + 0x4A8) == 0) {
                        *(u32 *)((u8 *)connection + 0x450) = v1 | 1;
                        *(s32 *)((u8 *)connection + 0x4A8) = 1;
                        if (*(void **)((u8 *)connection + 0x448) != NULL) {
                            libc_memset(blk0, 0, 0x10);
                            k = *(s32 *)((u8 *)connection + 0x450);
                            blk0[3] = *(s32 *)((u8 *)connection + 0x44C);
                            blk0[1] = k;
                            blk0[0] = (s32)connection;
                            blk0[2] = 0;
                            ((void (*)(void *))*(s32 *)((u8 *)connection + 0x448))(blk0);
                        }
                    }
                    s0 = dme_stream_api;
                    if (s0[0] != NULL && ((s32 (*)(void *))*(void **)((u8 *)s0[0] + 0x18))(connection) != 0 &&
                        *(s32 *)((u8 *)connection + 0x468) != 2) {
                        v = sp4C;
tail:
                        if (v == 1) {
                            ((void (*)(void *, s32))*(void **)((u8 *)s0[0] + 0xC))(connection, *(s32 *)((u8 *)connection + 0x404));
                        }
                    }
                }
            }
        }
        if (*(s32 *)((u8 *)local_client + 0xC) == 3) {
            ((void (*)(void *, s32, s32, s32))*(void **)((u8 *)net_object_context[0] + 0x94))(connection, 0, 0, 0);
        }
    }
    return 0;
}
