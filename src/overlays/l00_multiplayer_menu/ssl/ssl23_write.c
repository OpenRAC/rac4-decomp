/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004BFD40 (src/levels/39_multiplayer_menu/L39_004BF3A0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Ssl23WriteView {
    u8 pad0[0x1C];
    s32 in_handshake;
    s32 (*handshake_func)(struct Ssl23WriteView *);
} Ssl23WriteView;

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 *libc_errno_ptr(void);
extern s32 SSL_state(void *);
extern s32 ssl_undefined_function(void *);
extern s32 SSL_write(void *, u8 *, s32);

/* Complete negotiation for ssl before writing len bytes from buf. Return the write
 * count or handshake status. */
s32 ssl23_write(Ssl23WriteView *ssl, u8 *buf, s32 len) {
    s32 n;

    *libc_errno_ptr() = 0;
    if ((SSL_state(ssl) & 0x3000) && !ssl->in_handshake) {
        if (ssl->handshake_func == 0) {
            ERR_put_error(0x14, 0x79, 0x44D, 0, 0);
            return -1;
        }
        n = ssl->handshake_func(ssl);
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            ERR_put_error(0x14, 0x79, 0xE5, 0, 0);
            return -1;
        }
        return SSL_write(ssl, buf, len);
    } else {
        ssl_undefined_function(ssl);
        return -1;
    }
}
