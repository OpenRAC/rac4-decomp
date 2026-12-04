/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85 near miss.
 * BYTES 38/208 (16 words differ). The encoder result uses a different register and the associated header
 * stores are reordered. The direct send call relocation matches.
 * The candidate uses the shared menu_connection.h declarations and unsigned length arithmetic. Its object
 * bytes equal the earlier archive. On the requested state, it encodes data, writes type 0x14 and a three-byte
 * size, and records the pending length and next state before sending type 0x16. The indirect encoder has no
 * static relocation.
 * Run python3 tools/check_func.py --version pal func_L00_005271D8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005271D8.c --diff from the
 * official clone.
 */
#include "pal/menu_connection.h"

typedef struct {
    u8 pad00[0x14];
    u64 (*encode)(PalMenuConnection *connection, PalMenuBufferHandle *first,
                  PalMenuBufferHandle *second, void *data, s32 length, u8 *output);
} PalMenuConnectionEncoder;

/* Prepare pending output on the requested state, then send it. */
s32 func_L00_005271D8(PalMenuConnection *connection, s32 current, s32 next, void *data, s32 length)
{
    if (connection->f30 == current) {
        u8 *buffer = connection->pendingBuffer->data;
        PalMenuConnectionState *state = connection->state;
        PalMenuConnectionEncoder *codec = (PalMenuConnectionEncoder *)connection->methods->f54;
        u64 size = codec->encode(connection, state->fF8, state->fFC, data, length, buffer + 4);

        if (size == 0) {
            return -1;
        }
        *buffer++ = 0x14;
        buffer[0] = (u8)((size >> 16) & 0xFF);
        buffer[1] = (u8)((size >> 8) & 0xFF);
        buffer[2] = (u8)(size & 0xFF);
        connection->pendingBytes = (s32)((u32)size + 4);
        connection->f30 = next;
        connection->pendingOffset = 0;
    }
    return func_L00_00506480(connection, 0x16);
}
