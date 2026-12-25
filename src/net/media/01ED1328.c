/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 w[6];
} Block18;

typedef struct {
    s32 f0;
    s32 f4;
    u32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Params;

typedef struct {
    s32 f0;
    s32 f4;
    Params f8;
} Conn;

typedef struct {
    char _p0[0x468];
    s32 f468;
    char _p46C[0x488 - 0x46C];
    Conn *f488;
} Owner;

typedef struct {
    s32 f0;
    void (*f4)(void);
    Block18 f8;
} Request;

typedef struct {
    s32 w[4];
} Reply;

extern s32 func_01EA1E48(Owner *, s32, s32, s32, s32, s32, s32, u32, s32, void (*)(void));
extern Conn *net_media_session_create(s32, Params *);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 func_01EA4EE8(s32 **arg0);
extern s32 dme_default_address_options(s32 arg0);
extern s32 func_01EA37F0(s32, s32);
extern void net_media_receive_packet(void);
extern void func_01ED1320(void);

// Open a connection for owner from params (size up to 0x40): unless the owner
// is in state 2, pass the params to func_01EA1E48; copy them into a new
// connection (field f10 defaults to 2500), then, when the source from
// func_01EA4EE8 is of kind 3, send a request built from it.
s32 func_01ED1328(Owner *owner, s32 arg1, Params *params) {
    s32 *source;
    Conn *conn;
    s32 ret;
    Request req;
    Reply reply;

    source = 0;
    if (owner == 0) {
        return 0x17;
    }
    if (params->f0 == 0) {
        return 0x17;
    }
    if (params->f8 > 0x40) {
        return 0x17;
    }
    if (owner->f468 != 2) {
        ret = func_01EA1E48(owner, 1, 0, arg1, params->f14, params->f18, 1, params->f8, params->f1C, net_media_receive_packet);
        if (ret != 0) {
            return ret;
        }
    }
    conn = net_media_session_create(arg1, params);
    owner->f488 = conn;
    if (conn == 0) {
        return 0x29;
    }
    libc_memcpy(&conn->f8, params, 0x70);
    conn->f4 = 1;
    if (conn->f8.f10 == 0) {
        conn->f8.f10 = 2500;
    }
    ret = func_01EA4EE8(&source);
    if (ret != 0) {
        return ret;
    }
    if (source == 0) {
        return 0xA;
    }
    if (source[0] == 3) {
        ret = dme_default_address_options((s32)&req);
        if (ret != 0) {
            return ret;
        }
        req.f8 = *(Block18 *)source;
        req.f4 = func_01ED1320;
        ret = func_01EA37F0((s32)&req, (s32)&reply);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}
