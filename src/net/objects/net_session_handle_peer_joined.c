/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 b[8];
} NetAddr;

typedef struct {
    u32 handle;
    u8 pad04[0x9C];
    u8 *context;
    u8 padA4[4];
    void (*notify)(s32, s32, s32, s32);
    void (*joined)(u8 *, s32, NetAddr, s32);
    u8 padB0[8];
    void (*left)(s32 , s32, s32, s32, s32, s32, s32, s32, s32);
} EventSession;

typedef struct {
    u8 pad00[0x18];
    s32 (*join)(u32, s32, u8 *);
    u8 pad1C[0x50 - 0x1C];
    void (*connect)(u32, s32);
} NetHooks;

extern NetHooks *net_callbacks;
extern void dme_read_le16(u8 *, u16 *);
extern void dme_read_le32(u8 *, u32 *);
extern void rt_address_parse(NetAddr *, u8 *);
extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 net_session_is_index_valid(u32);

/* Reads a join packet (type 8, with a name) or a connect packet (type 9): checks its size, takes the peer's id, key and
   address from it, and tells the registered hooks and the session's callbacks about the peer. */
s32 net_session_handle_peer_joined(EventSession *session, s32 type, u8 *data, u32 size)
{
    NetAddr addr;
    u8 name[0x40];
    u16 id;
    u32 key;
    u32 handle;
    s32 source;
    s32 joining = 0;
    u32 one = 1;
    u8 *p;
    u32 used;

    if (type == 8) {
        joining = 1;
    } else if (type != 9) {
        return 2;
    }
    if (!(one < size)) {
        return 0xCB20;
    }
    dme_read_le16(data, &id);
    p = data + 2;
    source = id;
    dme_read_le32(p, &key);
    p = data + 6;
    used = 6;
    if (joining) {
        if (size - used != 0x50) {
            return 0xCB20;
        }
    } else {
        if (size - used != 0x10) {
            return 0xCB20;
        }
    }
    rt_address_parse(&addr, p);
    p += 0x10;
    if (joining) {
        libc_memcpy(name, p, 0x40);
        if (net_callbacks != NULL) {
            net_callbacks->join(session->handle & 0x7FFFFFFF, source, name);
        }
    } else {
        if (net_callbacks != NULL) {
            net_callbacks->connect(session->handle & 0x7FFFFFFF, source);
        }
        if (session->left != NULL) {
            handle = session->handle;
            session->left((s32)session->context, source, 0, 0, 0, 0, 0, 0, 0xF);
            if (net_session_is_index_valid(handle) == 0) {
                return 0xCB23;
            }
        }
    }
    if (session->joined != NULL) {
        handle = session->handle;
        session->joined(session->context, source, addr, joining);
        if (net_session_is_index_valid(handle) == 0) {
            return 0xCB23;
        }
    }
    return 0;
}
