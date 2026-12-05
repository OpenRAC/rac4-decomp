/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"

extern s32 func_L00_004FF300(PalMenuConnection *connection, void *buffer, s32 count);
extern void *func_0011A370(void *dest, const void *source, u32 size);

/* Copies from the pending reply while preserving the buffer cursor. */
s32 func_L00_004FF3E0(PalMenuConnection *connection, void *out, u32 count)
{
    PalConnectionBuffer *buffer = &connection->state->fB4;
    s32 copied;
    u32 available = buffer->available;

    if (available == 0 || buffer->command != 0x17) {
        copied = func_L00_004FF300(connection, out, 1);
        if (copied <= 0) {
            return copied;
        }
        available = ++buffer->available;
        buffer->offset--;
    }
    copied = available < count ? available : count;
    func_0011A370(out, buffer->buffer + buffer->offset, copied);
    return copied;
}
