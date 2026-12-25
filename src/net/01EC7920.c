/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad00[8];
    s32 session;
    s32 mode;
} Link;

typedef struct {
    u8 pad00[0x3C];
    s32 (*send)(s32, s32, u8 *, u32);
} Driver;

extern Driver *D_001681A0;
extern void *func_0011A518(void *, s32, u32);
extern void func_0011A370(void *, void *, u32);
extern s32 func_01EC7878(s32);
extern s32 func_01EA97E0(u8 *, s32);
extern s32 func_01EA9828(u8 *, u16);
extern void func_01EA9888(u8 *, s32);
extern s32 func_01EC6F70(Link *, u8 *, s32, s32);

/* Builds a message with a command byte and length, pads and maps the payload when the peer needs it, and sends it. */
s32 func_01EC7920(Link *link, void *data, u32 length, u32 command) {
    u8 buffer[0x48];
    u8 *cursor;
    s32 header;
    s32 handle;
    s32 remote;

    cursor = buffer;
    func_0011A518(buffer, 0, sizeof(buffer));
    handle = func_01EC7878(link->session);
    remote = handle != 0;
    if (length == 0) {
        remote = 0;
    }
    if (remote && link->mode != 1) {
        return 0xCB31;
    }
    command &= 0x7F;
    if (remote) {
        command |= 0x80;
    }
    header = 3;
    func_01EA97E0(cursor, command & 0xFF);
    func_01EA9828(cursor + 1, length);
    cursor += 3;
    if (remote) {
        cursor += 4;
        header = 7;
    }
    if (length != 0) {
        func_0011A370(cursor, data, length);
    }
    if (remote) {
        if ((handle & 0xE0000000) == 0xE0000000) {
            u32 rounded = length + 0x3F;
            rounded -= rounded & 0x3F;
            if (length < rounded) {
                u32 pad = rounded - length;
                func_0011A518(cursor + length, 0, pad);
                length = rounded;
            }
        }
        handle = D_001681A0->send(link->session & 0x7FFFFFFF, 0xFFFF, cursor, length);
        func_01EA9888(cursor - 4, handle);
    }
    header += length;
    return func_01EC6F70(link, buffer, header, 10000);
}
