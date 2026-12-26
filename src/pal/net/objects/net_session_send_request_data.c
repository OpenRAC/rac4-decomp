/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u8 pad00[8];
    s32 state;
    u8 pad0C[0x90];
    void *context;
} Peer;

extern s32 net_session_lock(void);
extern s32 net_session_unlock(void);
extern s32 net_session_find(s32);
extern s32 dme_write_le16(u8 *, s32);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 net_link_queue_message(void *, s32, s32, u8 *, u32, s32);

/* Build a variable-length peer message, with an optional two-byte identifier. */
s32 net_session_send_request_data(s32 index, s32 id, u8 size, u8 *data, u32 type)
{
    u8 bytes[0x290];
    s32 result = net_session_lock();
    s32 status;
    Peer *peer;
    u8 *cursor;
    s32 length;

    if (result)
        return result;
    if (type - 4 >= 3)
        return 0xCB20;
    peer = (Peer *)net_session_find(index);
    status = 2;
    if (peer) {
        status = 0xCB2D;
        if (peer->state == 8) {
            s32 marked = size | 0x80;
            bytes[0] = type;
            if (!id)
                marked = size;
            bytes[1] = marked;
            cursor = bytes + 2;
            length = 2;
            if (id) {
                dme_write_le16(cursor, (u16)id);
                cursor += 2;
                length += 2;
            }
            libc_memcpy(cursor, data, size);
            length += size;
            status = net_link_queue_message(peer->context, 0x2F, 0xFFFF, bytes, length, 0);
        }
    }
    net_session_unlock();
    return status;
}
