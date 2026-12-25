/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u8 b[0x20]; } Random;
typedef struct {
    s32 state;
    u32 suite;
    u8 pad08[0x44];
    u32 idLength;
    u8 id[0x40];
    Random random;
} Context;
extern s32 func_0011A2DC(const void *, const void *, s32);
extern void libc_memcpy(void *, const void *, s32);
extern void libc_assert_fail(char *file, s32 line, char *expr);
extern char D_00199F28[], D_0019A128[], D_0019A1B8[], D_0019A200[], D_0019A218[];

/* Reads the server's hello: its random bytes, session id and cipher suite (3, 4 or 5). A
   matching session id marks a resumed session. Returns the bytes read. */
s32 ssl_read_server_hello(Context *link, u8 *p, u32 size)
{
    u32 total;
    u32 length;
    u32 suite;
    u8 major, minor;

    major = *p++;
    minor = *p++;
    total = 2;
    if (major != 3 || minor != 0)
        libc_assert_fail(D_00199F28, 0x3C9, D_0019A1B8);
    link->random = *(Random *)p;
    p += 0x20;
    total += 0x20;
    length = *p++;
    total += 1;
    if (length != 0) {
        if (link->idLength == length && func_0011A2DC(link->id, p, length) == 0)
            link->state = 0x11;
        else
            libc_memcpy(link->id, p, length);
        p += length;
        total += length;
    }
    link->idLength = length;
    suite = *p++;
    suite <<= 8;
    suite += p[0];
    if (p[1] != 0)
        libc_assert_fail(D_00199F28, 0x3F1, D_0019A200);
    if (suite - 3 >= 2)
        libc_assert_fail(D_00199F28, 0x3F2, D_0019A218);
    total += 3;
    link->suite = suite;
    if (total != size)
        libc_assert_fail(D_00199F28, 0x3F7, D_0019A128);
    return total;
}
