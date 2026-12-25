/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004C2118. */
#include "pal/l00_hash_table.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x30];
    char *data;
} MenuReadBuffer;

typedef struct {
    u8 pad00[0x48];
    char *cursor;
    u8 pad4C[4];
    MenuReadBuffer *readBuffer;
    u8 pad54[0xC0];
    s32 capacity;
} MenuReadConnection;

extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);

/* Grows the read buffer to `n` bytes (0x8001 when not positive), keeping the read position.
   Returns 1, or 0 with an error. */
s32 ssl2_grow_read_buffer(MenuReadConnection *connection, s32 size)
{
    s32 offset;
    char *buffer;

    if (size <= 0) {
        size = 0x8001;
    }
    if (connection->capacity < size || connection->readBuffer->data == NULL) {
        buffer = connection->readBuffer->data;
        offset = (u32)connection->cursor - (u32)buffer;
        if (buffer != NULL) {
            buffer = func_L00_004FB200(buffer, size, connection->capacity);
        } else {
            buffer = func_L00_004FB1D8(size);
        }
        if (buffer == NULL) {
            goto failure;
        }
        connection->readBuffer->data = buffer;
        connection->cursor = buffer + offset;
        connection->capacity = size;
    }
    return 1;

failure:
    func_L00_004F89C8(0x14, 0xDA, 0x21, NULL, 0);
    return 0;
}
