/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Conn Conn;
struct Conn {
    char _p0[0x1A2];
    u16 host_index;
    u16 local_index;
    char _p1A6[0x1E];
    s32 f1C4;
    char _p1C8[0x40];
    void (*f208)(s32, u16, u16, u8 *, u8, u16, u16 *, u32, u8);
    void (*f20C)(s32, u16, u8 *, u8, u16, u8, u16);
    char _p210[0x8];
    s32 callback_context;
};

extern s32 dme_read_u8(u8 *arg0, u8 *arg1);
extern s32 dme_read_le16(u8 *arg0, u16 *arg1);
extern s32 net_id_is_valid(u32 arg0);
extern void *libc_memcpy(void *, const void *, u32);

/* Parses a received message of kind 1-14 and passes its fields to the f208 or f20C callback. */
s32 net_session_dispatch_game_message(Conn *session, u16 sender, u8 *message, u32 size) {
    u8 payload[0x80];
    u16 targets[0x3F8];
    u8 kind;
    u16 v;
    u8 payload_length;
    u16 ext;
    u32 off;
    u16 source;
    u16 id;
    u32 target_count;
    u32 type;

    target_count = 0;
    id = 0;
    source = 0xFFFF;
    payload_length = 0;
    ext = 0;
    dme_read_u8(message + 2, &kind);
    type = kind;
    switch (type) {
    case 7:
    case 8:
    case 9:
    case 10:
        dme_read_le16(message + 3, &v);
        id = v;
        if (type == 7) {
            dme_read_le16(message + 5, &v);
            source = v;
        }
        if (type == 8) {
            source = session->local_index;
        }
        break;
    case 11:
    case 12:
    case 13:
    case 14:
        dme_read_u8(message + 3, &payload_length);
        off = 4;
        if (payload_length & 0x80) {
            dme_read_le16(message + 4, &ext);
            off = 6;
            payload_length &= 0x7F;
        }
        libc_memcpy(payload, message + off, payload_length);
        off += payload_length;
        switch (type) {
        case 11:
            dme_read_le16(message + off, &v);
            off += 2;
            if (off < size) {
                target_count = v;
                libc_memcpy(targets, message + off, target_count * 2);
            } else {
                target_count = 1;
                targets[0] = v;
            }
            break;
        case 12:
            target_count = 1;
            targets[0] = session->local_index;
            break;
        case 13:
        case 14:
            target_count = 1;
            targets[0] = 0xFFFF;
            break;
        }
        break;
    case 1:
    case 2:
    case 3:
        dme_read_le16(message + 3, &v);
        id = v;
        if (net_id_is_valid(id) == 0) {
            return 2;
        }
        break;
    case 4:
    case 5:
    case 6:
        dme_read_u8(message + 3, &payload_length);
        off = 4;
        if (payload_length & 0x80) {
            dme_read_le16(message + 4, &ext);
            off = 6;
            payload_length &= 0x7F;
        }
        libc_memcpy(payload, message + off, payload_length);
        break;
    default:
        return 4;
    }
    if (session->local_index != session->host_index) {
        if (session->f208 != NULL) {
            session->f208(session->callback_context, source, id, payload, payload_length, ext, targets, target_count, type);
        }
    } else if (session->f1C4 != 0) {
        if (session->f20C != NULL) {
            session->f20C(session->callback_context, id, payload, payload_length, ext, type, sender);
        }
    } else {
        if (session->f208 != NULL) {
            session->f208(session->callback_context, source, id, payload, payload_length, ext, targets, target_count, type);
        }
    }
    return 0;
}
