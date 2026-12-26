#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C4198 (src/levels/39_multiplayer_menu/L39_004C4198.c, GPL-3.0), the same code in both games. */

typedef struct {
    char _p0[0x14];
    s32 sorted_cipher_list;
} T_004C4198;
typedef struct {
    char _p0[0x64];
    s32 sorted_cipher_list;
    char _p68[0xDC - 0x68];
    T_004C4198 *ctx;
} Type1;
/* Returns the connection's cipher list sorted by id, else its context's, else null. */
s32 ssl_get_sorted_ciphers(Type1 *ssl) {
    T_004C4198 *p;
    s32 w;
    if (ssl != 0) {
        if (ssl->sorted_cipher_list != 0) {
            return ssl->sorted_cipher_list;
        }
        p = ssl->ctx;
        if (p != 0) {
            w = p->sorted_cipher_list;
            if (w != 0) {
                return w;
            }
        }
    }
    return 0;
}
