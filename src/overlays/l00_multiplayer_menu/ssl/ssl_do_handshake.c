/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C4B30 (src/levels/39_multiplayer_menu/L39_004C4B30.c, GPL-3.0), the same code in both games. */

typedef struct Type1 Type1;
typedef struct {
    char _p0[0x2C];
    s32 (*renegotiate_check)(Type1 *);
} V_004C4B30;
struct Type1 {
    char _p0[0x8];
    V_004C4B30 *method;
    char _pC[0x20 - 0xC];
    s32 (*handshake_func)(Type1 *);
};
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 SSL_state(Type1 *);
/* Performs a pending renegotiation check and runs the handshake if one is in progress. Returns
   -1 if neither connect nor accept state was set. */
s32 ssl_do_handshake(Type1 *ssl) {
    s32 ret = 1;
    if (ssl->handshake_func == 0) {
        ERR_put_error(0x14, 0xB4, 0x90, 0, 0);
        return -1;
    }
    ssl->method->renegotiate_check(ssl);
    if ((SSL_state(ssl) & 0x3000) || (SSL_state(ssl) & 0x4000)) {
        ret = ssl->handshake_func(ssl);
    }
    return ret;
}
