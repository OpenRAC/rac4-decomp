/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_map_transport_error(s32);
extern void *net_media_get_session();
extern void *libc_memset(void *, s32, s32);
extern s32 dme_include_recipient(void *arg0, s32 arg1);
extern void dme_send_server_message(s32, void *, void *, void *);
extern s32 net_transport_api[];

typedef struct {
    void *p;
    s32 len;
} Ent;

typedef struct {
    Ent e[8];
    s32 total;
    s32 cnt;
} Iov;

// Builds a two-part request from the entry's header and id list and passes it to `dme_send_server_message`.
s32 net_media_announce_membership(void *conn) {
    u8 hdr[8];
    u8 flag[2];
    s32 req[12];
    Iov iov;
    Ent *b;
    s32 *l;
    s32 t;
    s32 off;
    u32 i;
    s32 error;
    u8 *media;

    media = net_media_get_session();
    if (media == NULL) {
        return 0x17;
    }
    error = dme_map_transport_error(((s32 (*)(s32, void *))*(s32 *)((u8 *)net_transport_api[0] + 0x14))(*(s32 *)((u8 *)conn + 0x474), hdr));
    if (error != 0) {
        return error;
    }
    *(s32 *)(hdr + 4) = *(s32 *)((u8 *)conn + 0x404);
    hdr[2] = media[0x78];
    if (media[0x78] == 0xFF) {
        return error;
    }
    if (*(s32 *)(media + 0x7C) == 0) {
        return error;
    }
    flag[1] = 0x20;
    b = iov.e;
    l = &b[0].len;
    iov.cnt = 0;
    iov.total = 0;
    flag[0] = 0;
    *l = 8;
    b[0].p = hdr;
    t = iov.cnt + 1;
    iov.total += 8;
    iov.cnt = t;
    if (t < 8) {
        off = t * 8;
        *(s32 *)((u8 *)l + off) = 2;
        *(void **)((u8 *)b + off) = flag;
        iov.total += 2;
        iov.cnt += 1;
    }
    libc_memset(req, 0, 0x30);
    req[1] = 0x100;
    req[11] = *(s32 *)media;
    for (i = 0; i < *(u32 *)media; i++) {
        if (((u16 *)*(u8 **)(media + 0x8C))[i] != 0xFFFE) {
            dme_include_recipient(&req[2], ((u16 *)*(u8 **)(media + 0x8C))[i]);
        }
    }
    dme_send_server_message(0x50, conn, req, b);
    *(s32 *)(media + 0x7C) = 0;
    return 0;
}
