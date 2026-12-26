/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 *func_00566230();
extern s64 func_005663E8(s32, s32, s32, s32);
extern s32 dnas_socket_error(s32);

/* Receives up to `length` bytes from a socket, stopping at end of stream. Returns the count or a
   negative DNAS error. */
s32 dnas_socket_read(s32 socket, s32 buffer, s32 length)
{
    s32 remaining = length;

    while (remaining > 0) {
        s32 received = func_005663E8(socket, buffer, remaining, 0);
        if (received < 0) {
            return dnas_socket_error(*func_00566230());
        }
        buffer += received;
        if (received == 0) {
            break;
        }
        remaining -= received;
    }

    return length - remaining;
}
