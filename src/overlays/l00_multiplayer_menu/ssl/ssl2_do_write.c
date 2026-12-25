/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C6020 (src/levels/39_multiplayer_menu/L39_004C5F70.c, GPL-3.0), the same code in both games. */

typedef struct Ssl {
    u8 pad0[0x3C];
    s32 *f3C;
    s32 f40;
    s32 f44;
} Ssl;
extern s32 ssl2_write(Ssl *, s32, s32);
/* Writes the rest of the SSL 2 handshake message in the init buffer. Returns 1 when it is all
   sent, 0 after a partial write and -1 on error. */
s32 ssl2_do_write(Ssl *ssl)
{
    s32 written = ssl2_write(ssl, ssl->f3C[1] + ssl->f44, ssl->f40);
    if (written == ssl->f40) {
        return 1;
    }
    if (written < 0) {
        return -1;
    }
    ssl->f40 -= written;
    ssl->f44 += written;
    return 0;
}
