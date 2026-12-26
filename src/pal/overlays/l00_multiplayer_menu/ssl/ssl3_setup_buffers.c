/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "pal/l00_hash_table.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);
extern s32 ssl3_grow_read_buffer(PalMenuConnection *connection, s32 requested);
extern void evp_digest_update_pal(PalMenuBufferHandle *handle, const u8 *buffer, u32 length);
extern void *libc_memset(void *, s32, u32);

s32 ssl3_setup_buffers(PalMenuConnection *connection)
{
    s32 size;
    void *buffer;

    if (connection->state->f94 == NULL) {
        if (ssl3_grow_read_buffer(connection, connection->f114) == 0) {
            goto failure;
        }
    }
    if (connection->state->fAC == NULL) {
        s32 length = connection->f110;
        if ((u32)length - 1 >= 0x4000) {
            connection->f110 = 0x4000;
            length = 0x4000;
        }
        size = length + 0x39;
        buffer = crypto_malloc(size);
        if (buffer == NULL) {
            goto failure;
        }
        connection->state->fAC = buffer;
        connection->state->fB0 = size;
    }
    connection->f48 = connection->state->f94;
    return 1;

failure:
    ERR_put_error_pal(0x14, 0x9D, 0x21, NULL, 0);
    return 0;
}

void ssl3_update_finished_digests(PalMenuConnection *connection, const u8 *buffer, u32 length)
{
    evp_digest_update_pal(connection->state->fF8, buffer, length);
    evp_digest_update_pal(connection->state->fFC, buffer, length);
}

s64 ssl3_default_timeout(void)
{
    return 0x1C20;
}

void ssl3_cleanup_key_block(PalMenuConnection *connection)
{
    PalMenuConnectionState *state = connection->state;
    u8 *buffer = state->f188;
    if (buffer != NULL) {
        libc_memset(buffer, 0, state->f184);
        crypto_free(connection->state->f188);
        connection->state->f188 = NULL;
    }
    connection->state->f184 = 0;
}
