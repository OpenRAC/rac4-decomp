/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"

extern s32 func_L00_00516E90__pal(void *io, u8 *destination, s32 length);

s32 func_L00_004FC1C8(PalMenuConnection *connection, u32 length)
{
    u32 offset = connection->f4C;
    if (offset < length) {
        u8 *destination = connection->f48;
        s32 count;

        goto read;
        error:
            return count;

        do {
        read:
            connection->f18 = 3;
            count = func_L00_00516E90__pal(connection->f0C, destination + offset, length - offset);
            if (count <= 0) {
                goto error;
            }
            connection->f18 = 1;
            offset = connection->f4C + count;
            connection->f4C = offset;
        } while (offset < length);
        return offset;
    }
    return length;
}
