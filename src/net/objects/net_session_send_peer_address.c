/* cflags: @ee32-040921 @eeas -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { NetAddressWords words __attribute__((packed)); } Addr;

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    Addr addr;
    u16 f18;
    u8 pad1A[2];
    u32 f1C;
    u8 pad20[0x44];
    u16 f64;
    u8 pad66[2];
    u16 f68;
    u8 pad6A[0x22];
    s32 f8C;
} Session;

typedef struct {
    u8 pad0[8];
    s32 session_index;
} NetLink;

extern u8 net_peer_address_message[];
extern s32 net_peer_address_message_size(void);
extern void *libc_memset(void *, s32, s32);
extern s32 dme_write_le32(u8 *, u32);
extern s32 dme_write_le16(u8 *, s32);
extern s32 dme_application_id(void);
extern s32 rt_address_format(u8 *, NetAddressWords);
extern void net_clock_get(s32 *);
extern s32 net_link_queue_message(void *, s32, s32, u8 *, u32, s32);

/* Send the session's address and ports to the connection that owns it. */
s32 net_session_send_peer_address(Session *s, NetLink *conn)
{
    s32 err = 2;
    u8 *p = net_peer_address_message;
    u8 *buf;
    if (s->f0 != conn->session_index) {
        return err;
    }
    err = 0xCB20;
    if (net_peer_address_message_size() != 0x20) {
        return err;
    }
    buf = p;
    libc_memset(p, 0, 0x20);
    dme_write_le32(p, s->f1C);
    p += 4;
    dme_write_le32(p, dme_application_id());
    p += 4;
    rt_address_format(p, s->addr.words);
    p += 0x10;
    dme_write_le16(p, s->f18);
    p += 2;
    dme_write_le16(p, s->f64);
    p += 2;
    dme_write_le32(p, s->f68);
    err = net_link_queue_message(conn, 0x16, 0xFFFF, buf, 0x20, 0xC0);
    if (err != 0) {
        return err;
    }
    net_clock_get(&s->f8C);
    return 0;
}
