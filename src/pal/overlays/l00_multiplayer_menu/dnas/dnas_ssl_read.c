/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004B9160. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct Type1 Type1;

extern s32 ssl_read(Type1 *handle, void *buffer, s32 length);
extern s32 *func_L00_00566730(void);
extern s32 func_L00_004F58C0(s32 error);

/* Reads up to `length` bytes through SSL, stopping at end of stream. Returns the bytes read or a
   negative DNAS error. */
s32 dnas_ssl_read(Type1 *ssl, u8 *buffer, s32 length)
{
    s32 remaining;
    s32 received;

    for (remaining = length; remaining > 0; remaining -= received, buffer += received) {
        received = ssl_read(ssl, buffer, remaining);
        if (received < 0) {
            if (*func_L00_00566730() == 0x71) {
                return func_L00_004F58C0(*func_L00_00566730());
            }
            return -0x262;
        }
        if (received == 0) {
            break;
        }
    }
    return length - remaining;
}
