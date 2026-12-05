/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. BYTES 10/164. Ten words differ because $s0 and $s2 hold the remaining count and cursor in the reverse order.
 * Compare with: python tools/check_func.py --version pal func_L00_004FC120 nonmatching/pal/l00_multiplayer_menu/func_L00_004FC120.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[4];
    u8 *data;
} PalMenuTransportBuffer;

typedef struct {
    u8 pad00[0xC];
    void *f0C;
    void *f10;
    u8 pad14[4];
    s32 f18;
    u8 pad1C[0x20];
    PalMenuTransportBuffer *f3C;
    s32 f40;
    s32 f44;
    u8 *f48;
    u32 f4C;
} PalMenuConnection;

extern s32 func_L00_00516FB0(void *io, const u8 *source, s32 length);

s32 func_L00_004FC120(PalMenuConnection *connection)
{
    s32 remaining = connection->f40;
    s32 offset = connection->f44;
    u8 *source = connection->f3C->data;
    s32 count;

    for (;;) {
        connection->f18 = 2;
        count = func_L00_00516FB0(connection->f10, source + offset, remaining);
        if (count <= 0) {
            connection->f40 = remaining;
            connection->f44 = offset;
            return count;
        }
        connection->f18 = 1;
        if (count == remaining) {
            return offset + count;
        }
        offset += count;
        remaining -= count;
    }
}
