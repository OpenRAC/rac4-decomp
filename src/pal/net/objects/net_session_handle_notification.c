/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u32 id;
    u8 pad04[0x60];
    u32 self;
    u8 pad68[0x38];
    void *user;
    u8 padA4[0x14];
    void (*notify)(void *, u32, u32, u8 *, u32, u32, u16 *, u32, u32);
} Session;

extern s32 dme_read_u8(u8 *, u8 *);
extern s32 dme_read_le16(u8 *, u16 *);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 net_session_is_index_valid(u32);

/* Decode a session notification and dispatch its optional recipient list. */
s32 net_session_handle_notification(Session *session, s32 type, u8 *data, u32 size)
{
    u16 value;
    u8 code;
    u8 length = 0;
    u8 text[128];
    u16 recipients[1016];
    u16 tag = 0;
    u32 target = 0xFFFF;
    u32 count = 0;
    u32 source = 0;
    u32 kind;
    u32 minimum = 1;
    u32 used;
    u8 *cursor = data;

    if (type != 0x30)
        return 2;
    if (size <= minimum)
        return 0xCB20;
    dme_read_u8(cursor++, &code);
    kind = code;
    if (kind - 7 < 3) {
        dme_read_le16(cursor, &value);
        cursor = data + 3;
        source = value;
        if (kind == 7) {
            dme_read_le16(cursor, &value);
            target = value;
        }
        if (kind == 8)
            target = session->self;
    } else {
        if (kind - 11 >= 3)
            return 4;
        dme_read_u8(cursor, &length);
        cursor = data + 2;
        used = 2;
        if (length & 0x80) {
            dme_read_le16(cursor, &tag);
            cursor = data + 4;
            used = 4;
            length &= 0x7F;
        }
        libc_memcpy(text, cursor, length);
        cursor += length;
        used += length;
        switch (kind) {
        case 11:
            dme_read_le16(cursor, &value);
            used += 2;
            cursor += 2;
            if (used < size) {
                count = value;
                libc_memcpy(recipients, cursor, count * 2);
            } else {
                count = 1;
                recipients[0] = value;
            }
            break;
        case 12:
            count = 1;
            recipients[0] = session->self;
            break;
        case 13:
            count = 1;
            recipients[0] = 0xFFFF;
            break;
        }
    }
    if (session->notify != NULL) {
        u32 id = session->id;
        session->notify(session->user, target, source, text, length, tag, recipients, count, kind);
        if (net_session_is_index_valid(id) == 0)
            return 0xCB23;
    }
    return 0;
}
