/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing -fno-gcse */
#include "pal/menu_connection.h"
#include "pal/l00_hash_table.h"
#include "names/pal/levels.h"

s32 ssl3_grow_read_buffer(PalMenuConnection *connection, s32 requested)
{
    s32 offset = 0;
    s32 required = 0x4805;
    s32 relocate = 0;
    u8 *buffer;
    PalMenuConnectionState *state;

    if (offset < requested) {
        required = requested;
    }
    if (connection->f114 >= required) {
        state = connection->state;
        if (state->f94 != NULL) {
            goto success;
        }
    } else {
        state = connection->state;
    }
    buffer = state->f94;
    if (connection->f48 != NULL && buffer != NULL) {
        offset = (u32)connection->f48 - (u32)buffer;
        relocate = 1;
    }
    if (buffer != NULL) {
        buffer = crypto_realloc(buffer, required, state->f98);
    } else {
        buffer = crypto_malloc(required);
    }
    if (buffer == NULL) {
        return 0;
    }
    connection->state->f94 = buffer;
    connection->f114 = required;
    connection->state->f98 = required;
    if (relocate) {
        connection->f48 = connection->state->f94 + offset;
    }
success:
    return 1;
}
