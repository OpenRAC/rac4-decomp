/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_map_transport_error(s32);
extern void *net_media_get_session();
extern void *libc_memset(void *, s32, s32);
extern s32 dme_include_recipient(void *arg0, s32 arg1);
extern s32 dme_send_server_message(s32, void *, void *, void *);
extern u16 *net_media_get_channel_talkers();
extern s32 net_clock_get(void *);
typedef struct {
    u8 pad[0x14];
    s32 (*f14)(s32, void *);
    s32 (*f18)(s32, void *);
    u8 pad1C[0x54];
    s32 (*f70)(s32, u8, void *);
} MediaTransportApi;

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

#define IOV_PUSH(l, ptr, n) \
    if ((l).cnt < 8) { \
        (l).e[(l).cnt].p = ptr; \
        (l).e[(l).cnt].len = n; \
        (l).total += n; \
        (l).cnt++; \
    }

/* Asks the channel's server for a slot to talk in, or grants it itself when it is the server,
   through `dme_send_server_message`. */
s32 net_media_request_talker_slot(void *arg0) {
    struct { u16 seq; u8 part; u8 pad; s32 id; } hdr;
    u8 flag[2];
    s32 req[12];
    Iov iov;
    u16 other;
    u32 want;
    u32 i;
    s32 ret;
    s32 err;
    s32 ok;
    u32 n;
    u16 *ids;
    u8 *e;

    e = net_media_get_session(arg0);
    if (e == NULL) {
        return 0x1E;
    }
    err = dme_map_transport_error(((MediaTransportApi *)net_transport_api[0])->f14(*(s32 *)((u8 *)arg0 + 0x474), &hdr));
    if (err != 0) {
        return err;
    }
    hdr.part = e[0x78];
    hdr.id = *(s32 *)((u8 *)arg0 + 0x404);
    err = dme_map_transport_error(((MediaTransportApi *)net_transport_api[0])->f18(*(s32 *)((u8 *)arg0 + 0x474), &other));
    if (err != 0) {
        return err;
    }
    err = dme_map_transport_error(((MediaTransportApi *)net_transport_api[0])->f70(*(s32 *)((u8 *)arg0 + 0x474), e[0x78], &want));
    if (err != 0) {
        return err;
    }
    if (hdr.seq == other) {
        ids = net_media_get_channel_talkers(arg0, hdr.part);
        if (ids == NULL) {
            return 0;
        }
        n = *(u32 *)(e + 0x14);
        ok = n + 1 == want;
        if (!ok) {
            for (i = 0; i < n; i++) {
                if (ids[i] == 0xFFFE) {
                    ok = 1;
                    break;
                }
            }
        }
        if (ok) {
            *(s32 *)(e + 0x7C) = 1;
            net_clock_get(e + 0x80);
            flag[1] = 0x1F;
            iov.cnt = 0;
            iov.total = 0;
            flag[0] = 0;
            IOV_PUSH(iov, &hdr, 8);
            IOV_PUSH(iov, flag, 2);
            libc_memset(req, 0, 0x30);
            req[1] = 0x100;
            req[11] = *(s32 *)e;
            for (i = 0; i < *(u32 *)e; i++) {
                if (((u16 *)*(u8 **)(e + 0x8C))[i] != 0xFFFE) {
                    dme_include_recipient(&req[2], ((u16 *)*(u8 **)(e + 0x8C))[i]);
                }
            }
            ret = dme_send_server_message(0x50, arg0, req, iov.e);
            if (ret != 0) {
                return ret;
            }
        }
    } else {
        flag[1] = 0x1E;
        iov.cnt = 0;
        iov.total = 0;
        flag[0] = 0;
        IOV_PUSH(iov, &hdr, 8);
        IOV_PUSH(iov, flag, 2);
        libc_memset(req, 0, 0x30);
        req[1] = other;
        req[11] = *(s32 *)e;
        ret = dme_send_server_message(0x10, arg0, req, iov.e);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}
