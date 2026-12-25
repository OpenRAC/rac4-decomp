/* cflags: @ee32-040921 -O2 -G0 -mcheck-zero-division */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
    u8 padC[0x64];
    s32 f70;
    s32 f74;
    u8 pad78[0x24];
    s32 f9C;
    void *fA0;
    void (*fA4)(void *, s32, s32, s32, s32);
} Type1;

extern s8 D_00197B38[];
extern s32 dme_read_le16(u8 *, u16 *);
extern s32 func_01EC78E8(u32, u8, u8, s32);
extern s32 net_session_is_index_valid(u32);
extern s32 func_01EC78C8(s32);
extern s32 func_01EC52E0(s32);
extern s32 func_01EC5328(Type1 *);
extern void libc_puts(void *);

/* Reads the answer to a request, its code and an optional second word, and takes the session to its next state. */
s32 func_01EC8930(Type1 *net_session, s32 message_type, u8 *data, u32 size) {
    u16 security_mode;
    u16 version;
    u32 base = 100;
    u32 used = 2;
    u8 *rest;
    u8 major;
    u8 minor;
    s32 ret;

    dme_read_le16(data, &version);
    rest = data + 2;
    major = version / base;
    minor = version % 100;
    if ((u8)func_01EC78E8(net_session->f4, major, minor, 0) == 0) {
        net_session->f8 = 0xB;
        if (net_session->fA4 != NULL) {
            s32 session = net_session->f0;

            net_session->fA4(net_session->fA0, 0, 0, 0, 3);
            if (net_session_is_index_valid(session) == 0) {
                ret = 0xCB23;
                goto out;
            }
        }
        goto ok;
    }
    net_session->f70 = major * base + minor;
    if (used < size) {
        dme_read_le16(rest, &security_mode);
        net_session->f74 = security_mode;
    }
    if (func_01EC78C8(net_session->f0) != 0) {
        if (net_session->f74 == 1) {
            ret = func_01EC52E0(net_session->f9C);
            if (ret != 0) {
                goto out;
            }
            net_session->f8 = 3;
            goto ok;
        }
        libc_puts(D_00197B38);
        ret = 0xCB33;
        goto out;
    }
    ret = func_01EC5328(net_session);
    if (ret != 0) {
        goto out;
    }
    net_session->f8 = 4;
ok:
    ret = 0;
out:
    return ret;
}
