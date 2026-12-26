/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"
typedef struct { s32 a, id; s32 b[5], mode, key, c[34], len; u8 *data; void *ctx; } Msg;
typedef struct { u8 pad[0x3C]; s32 state; } Net;
typedef struct { s32 v[3]; } Extra;
extern Net *dme_runtime;
extern s32 dme_lan_query_enabled;
extern s32 D_00167F24;
extern void *libc_memset(void *, s32, u32);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 dme_read_le16(u8 *, u16 *);
extern void dme_read_lan_query(Msg *, u8 *);
extern s32 dme_answer_lan_query(Msg *, Extra *, void *);
extern void *dme_connection_at(s32);
extern s32 dme_is_local_host(void *, s32 *);

/* Parses the chunks of a LAN packet and, when the runtime is running, passes the query to the
   answering code, for each eligible local player where needed. Returns the packet length. */
s32 dme_handle_lan_query(s32 a, s32 b, s32 c, u8 *packet)
{
    u8 data[0x130];
    Msg query;
    Extra extra;
    struct { u16 type, len; } chunk;
    u8 tmp[0x94];
    s32 flag;
    u8 *p;
    s32 n;
    void *player;

    if (dme_lan_query_enabled != 1)
        return *(u16 *)packet;
    if (dme_runtime->state != 2)
        return *(u16 *)packet;
    libc_memset(&query, 0, sizeof(query));
    libc_memset(&extra, 0, sizeof(extra));
    p = packet + 2;
    while (p - packet < *(u16 *)packet) {
        dme_read_le16(p, &chunk.type);
        p += 2;
        dme_read_le16(p, &chunk.len);
        p += 2;
        switch (chunk.type) {
        case 0x8001:
            libc_memset(tmp, 0, sizeof(tmp));
            n = sizeof(tmp);
            if (chunk.len < sizeof(tmp))
                n = chunk.len;
            libc_memcpy(tmp, p, n);
            p += n;
            if ((u64)n < chunk.len)
                p += chunk.len - n;
            dme_read_lan_query(&query, tmp);
            break;
        case 0x8002:
            libc_memcpy(data, p, chunk.len);
            query.data = data;
            p += chunk.len;
            query.len = chunk.len;
            break;
        default:
            p += chunk.len;
        }
    }
    if (D_00167F24 && query.id == 2) {
        if (dme_answer_lan_query(&query, &extra, 0))
            return *(u16 *)packet;
    } else if (!D_00167F24 && query.id == 0) {
        flag = 0;
        for (n = 0; n < 4; n++) {
            player = dme_connection_at(n);
            if (player) {
                if (dme_is_local_host(player, &flag))
                    return *(u16 *)packet;
                if (flag && dme_answer_lan_query(&query, &extra, player))
                    return *(u16 *)packet;
            }
        }
    } else if (query.id == 1) {
        if (dme_answer_lan_query(&query, &extra, 0))
            return *(u16 *)packet;
    }
    return *(u16 *)packet;
}
