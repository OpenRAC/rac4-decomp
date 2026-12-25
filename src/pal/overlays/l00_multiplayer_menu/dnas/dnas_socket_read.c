/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern s64 func_L00_005668E8(s32, u8 *, s32, s32);
extern s32 *func_L00_00566730(void);
extern s32 func_L00_004F58C0(s32);

/* Receives up to `length` bytes from a socket, stopping at end of stream. Returns the count or a
   negative DNAS error. */
s32 dnas_socket_read(s32 socket, u8 *buf, s32 size)
{
    s32 left;
    s32 n;

    for (left = size; left > 0; ) {
        n = func_L00_005668E8(socket, buf, left, 0);
        if (n < 0) {
            return func_L00_004F58C0(*func_L00_00566730());
        }
        if (n == 0) {
            break;
        }
        left -= n;
        buf += n;
    }
    return size - left;
}
