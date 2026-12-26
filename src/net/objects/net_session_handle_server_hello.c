/* cflags: @ee32-040921 -O2 -G0 -mcheck-zero-division */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 session_id;
    u32 role;
    s32 state;
    u8 padC[0x64];
    s32 server_version;
    s32 security_mode;
    u8 pad78[0x24];
    s32 link;
    void *user_data;
    void (*status_callback)(void *, s32, s32, s32, s32);
} NetSession;

extern s8 str_rt_msg_client_process_server_hello[];
extern s32 dme_read_le16(u8 *, u16 *);
extern s32 net_session_is_version_supported(u32, u8, u8, s32);
extern s32 net_session_is_index_valid(u32);
extern s32 net_session_uses_security(s32);
extern s32 net_link_send_key(s32);
extern s32 net_session_send_join_request(NetSession *);
extern void libc_puts(void *);

/* Reads the answer to a request, its code and an optional second word, and takes the session to its next state. */
s32 net_session_handle_server_hello(NetSession *net_session, s32 message_type, u8 *data, u32 size) {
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
    if ((u8)net_session_is_version_supported(net_session->role, major, minor, 0) == 0) {
        net_session->state = 0xB;
        if (net_session->status_callback != NULL) {
            s32 session = net_session->session_id;

            net_session->status_callback(net_session->user_data, 0, 0, 0, 3);
            if (net_session_is_index_valid(session) == 0) {
                ret = 0xCB23;
                goto out;
            }
        }
        goto ok;
    }
    net_session->server_version = major * base + minor;
    if (used < size) {
        dme_read_le16(rest, &security_mode);
        net_session->security_mode = security_mode;
    }
    if (net_session_uses_security(net_session->session_id) != 0) {
        if (net_session->security_mode == 1) {
            ret = net_link_send_key(net_session->link);
            if (ret != 0) {
                goto out;
            }
            net_session->state = 3;
            goto ok;
        }
        libc_puts(str_rt_msg_client_process_server_hello);
        ret = 0xCB33;
        goto out;
    }
    ret = net_session_send_join_request(net_session);
    if (ret != 0) {
        goto out;
    }
    net_session->state = 4;
ok:
    ret = 0;
out:
    return ret;
}
