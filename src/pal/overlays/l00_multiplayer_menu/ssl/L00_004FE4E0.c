/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "pal/l00_hash_table.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);
extern s32 func_L00_004FE5B0(PalMenuConnection *connection, s32 requested);
extern void func_L00_00519A78(PalMenuBufferHandle *handle, const u8 *buffer, u32 length);
extern void *libc_memset(void *, s32, u32);

s32 func_L00_004FE4E0(PalMenuConnection *connection)
{
    s32 size;
    void *buffer;

    if (connection->state->f94 == NULL) {
        if (func_L00_004FE5B0(connection, connection->f114) == 0) {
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
        buffer = func_L00_004FB1D8(size);
        if (buffer == NULL) {
            goto failure;
        }
        connection->state->fAC = buffer;
        connection->state->fB0 = size;
    }
    connection->f48 = connection->state->f94;
    return 1;

failure:
    func_L00_004F89C8(0x14, 0x9D, 0x21, NULL, 0);
    return 0;
}

void func_L00_004FE6F8(PalMenuConnection *connection, const u8 *buffer, u32 length)
{
    func_L00_00519A78(connection->state->fF8, buffer, length);
    func_L00_00519A78(connection->state->fFC, buffer, length);
}

s64 func_L00_004FE750(void)
{
    return 0x1C20;
}

void func_L00_00528288(PalMenuConnection *connection)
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
