/* cflags: @ee32-040921 -O2 -G0 */
/* PAL near miss. BYTES 4/908 (1 words differ).
 * Check: python3 tools/check_func.py --version pal func_01EC7368 nonmatching/pal/net/func_01EC7368.c --diff */
#include "common.h"

typedef struct {
    s32 kind;
    s32 target;
    s32 flags;
    u32 length;
    s32 count;
    u8 data[512];
} Batch;

typedef struct {
    u8 pad00[8];
    s32 id;
    s32 state;
    u8 pad10[0x10];
    u32 timer[2];
    u8 pad28[0x44];
    u8 buffer[0x18];
    Batch batch;
} Peer;

typedef struct {
    u32 id;
    s32 mode;
    u8 pad08[0x68];
    u32 version;
} Session;

typedef struct {
    u8 pad00[0x3C];
    u32 (*process)(u32, u32, u8 *, u32);
} Methods;

extern Methods *D_001681A0;
extern s32 D_001695DC[];
extern s32 func_01EC5280(s32);
extern s32 func_01EC57D8(Peer *, u32);
extern s32 func_01EC7878(s32);
extern s32 func_01EA7338(u8 *, u8 **);
extern s32 func_01EA97E0(u8 *, u8);
extern s32 func_01EA9828(u8 *, u16);
extern s32 func_01EA9800(u8 *, u8 *);
extern s32 func_01EA9888(u8 *, u32);
extern s32 func_01EA6E18(u8 *, u32);
extern void *func_0011A370(void *, const void *, u32);
extern void *func_0011A518(void *, s32, u32);

/* Emit a queued batch into the peer's outgoing buffer. */
s32 func_01EC7368(Peer *peer)
{
    u8 prefix;
    u8 *start = NULL;
    u8 *buffer = peer->buffer;
    u32 *timer;
    u8 wireKind;
    Session *session;
    Batch *batch;
    u32 length;
    s32 kind;
    s32 result;
    u32 tag;
    s32 extended;
    u8 *cursor;
    u32 written;

    prefix = 0;
    session = (Session *)func_01EC5280(peer->id);
    if (buffer == NULL)
        return 3;
    batch = &peer->batch;
    if (batch == NULL)
        return 3;
    kind = batch->kind & 0x7F;
    length = batch->length;
    timer = peer->timer;
    if (timer == NULL)
        return 3;
    if (batch->count == 0)
        return 0;
    if (length + 0x48 > 0x248)
        return 2;
    result = func_01EC57D8(peer, length + 0x48);
    if (result != 0)
        return result;
    tag = func_01EC7878(peer->id);
    extended = tag != 0;
    if (extended && peer->state != 1)
        return 0xCB31;
    result = func_01EA7338(buffer, &start);
    if (result != 0)
        return result;
    cursor = start;
    written = 0;
    if (extended && length != 0)
        cursor += 7;
    else
        cursor += 3;
    if (kind == 3 || kind == 0x33 || kind == 0x1B) {
        if (kind == 0x33) {
            func_01EA97E0(cursor++, batch->flags);
            ++written;
        }
        func_01EA9828(cursor, batch->target);
        cursor += 2;
        written += 2;
    }
    if ((kind == 4 || kind == 0x34) && session->version >= 110) {
        u8 *data;
        if (kind == 0x34) {
            func_01EA97E0(cursor++, batch->flags);
            ++written;
        }
        data = batch->data;
        func_01EA9800(data, &prefix);
        if (prefix & 0x80)
            prefix = (prefix & 0x7F) + 3;
        else
            ++prefix;
        func_0011A370(cursor, data, prefix);
        written += prefix;
        cursor += prefix;
    }
    if (prefix < length) {
        length -= prefix;
        func_0011A370(cursor, batch->data + prefix, length);
        if (extended) {
            if ((tag & 0xE0000000) == 0xE0000000) {
                u32 padded = length + 63;
                padded -= padded % 64;
                if (length < padded) {
                    u32 extra = padded - length;
                    func_0011A518(cursor + length, 0, extra);
                    length = padded;
                }
            }
            if (D_001695DC[0] != 0 || session->mode != 1 ||
                (((u32)kind - 2 >= 3) && kind != 0x32 && kind != 0x33 && kind != 0x34))
                tag = D_001681A0->process(peer->id & 0x7FFFFFFF, 0xFFFF, cursor, length);
        }
        cursor += length;
        written += length;
    }
    wireKind = kind | (extended ? 0x80 : 0);
    start[0] = wireKind;
    func_01EA9828(start + 1, written);
    if (extended && length != 0)
        func_01EA9888(start + 3, tag);
    result = func_01EA6E18(buffer, cursor - start);
    if (result != 0)
        return result;
    if ((u32)(cursor - start) > 0x248)
        return 2;
    batch->length = 0;
    batch->count = 0;
    return 0;
}
