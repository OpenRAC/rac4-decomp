/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    s32 f00;
    u8 pad04[0x98];
    void *active;
} Session;

typedef struct {
    u16 value;
    u16 f02;
} Capability;

extern const Capability D_001979A0[];
extern const Capability D_001979A8[];
extern s32 func_01EC78C8(s32 session);
extern s32 dme_heap_calloc(s32 *buffer, s64 size);
extern s32 dme_heap_free(s32 *buffer);
extern s32 dme_write_u8(u8 *buffer, s32 value);
extern s32 dme_write_le16(u8 *buffer, s32 value);
extern s32 net_link_send_all(s32 peer, s32 buffer, s32 size, u32 timeout);

/* Emit the capability record for the current session. */
s32 func_01EC87E8__pal(Session *session)
{
    s32 address = 0;
    s32 extended = func_01EC78C8(session->f00);
    s32 result;
    s32 status = dme_heap_calloc(&address, 13);
    u8 *cursor;
    u32 i;

    if (status != 0)
        return status;
    cursor = (u8 *)address;
    dme_write_u8(cursor, 0x24);
    dme_write_le16(cursor + 1, 10);
    cursor += 3;
    dme_write_le16(cursor, 2);
    cursor += 2;
    i = 0;
    do {
        dme_write_le16(cursor, D_001979A0[i].value);
        ++i;
        cursor += 2;
    } while (i < 2);
    dme_write_le16(cursor, 1);
    cursor += 2;
    if (extended != 0) {
        i = 0;
        do {
            dme_write_le16(cursor, D_001979A8[i].value);
            ++i;
            cursor += 2;
        } while (i < 1);
    } else {
        dme_write_le16(cursor, 0);
    }
    result = net_link_send_all((s32)session->active, address, 13, 10000);
    if (address != 0)
        dme_heap_free(&address);
    return result;
}
