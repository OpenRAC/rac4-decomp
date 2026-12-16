/* cflags: @ee32-040921 -O2 -G0 -fno-gcse */
#include "common.h"

typedef struct {
    u8 pad00[8];
    s32 state;
    u8 pad0C[0x90];
    void *context;
} Peer;

extern s32 func_01EC3460(void);
extern s32 func_01EC3498(void);
extern s32 func_01EC5280(s32);
extern s32 func_01EA9828(u8 *, s32);
extern void *func_0011A370(void *, const void *, u32);
extern s32 func_01EC5618(void *, s32, s32, u8 *, u32, s32);

/* Build a variable-length peer message, with an optional two-byte identifier. */
s32 func_01EC84A8__pal(s32 index, s32 id, u8 size, u8 *data, u32 type)
{
    u8 bytes[0x290];
    s32 result = func_01EC3460();
    s32 status;
    Peer *peer;
    u8 *cursor;
    s32 length;

    if (result)
        return result;
    if (type - 4 >= 3)
        return 0xCB20;
    peer = (Peer *)func_01EC5280(index);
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
                func_01EA9828(cursor, (u16)id);
                cursor += 2;
                length += 2;
            }
            func_0011A370(cursor, data, size);
            length += size;
            status = func_01EC5618(peer->context, 0x2F, 0xFFFF, bytes, length, 0);
        }
    }
    func_01EC3498();
    return status;
}
