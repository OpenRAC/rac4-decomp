/* cflags: @ee29 -O2 -G0 */
#include "pal/menu_connection.h"

extern s32 func_L00_005054C0(PalMenuConnection *connection, s32 type, u8 *data, s32 length);

s32 func_L00_00506480(PalMenuConnection *connection, s32 type)
{
    s32 sent = func_L00_005054C0(connection, type, connection->pendingBuffer->data + connection->pendingOffset,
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
