/* cflags: @ee29 -O2 -G0 */
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

extern s32 ssl3_write_bytes(PalMenuConnection *connection, s32 type, u8 *data, s32 length);

/* Writes the rest of the SSL 3 handshake message in the init buffer as records of the given
   type. Returns 1 when done, 0 after a partial write and -1 on error. */
s32 func_L00_00506480(PalMenuConnection *connection, s32 type)
{
    s32 sent = ssl3_write_bytes(connection, type, connection->pendingBuffer->data + connection->pendingOffset,
                                connection->pendingBytes);
    if (sent == connection->pendingBytes) {
        return 1;
    }
    if (sent < 0) {
        return -1;
    }
    connection->pendingBytes -= sent;
    connection->pendingOffset += sent;
    return 0;
}
