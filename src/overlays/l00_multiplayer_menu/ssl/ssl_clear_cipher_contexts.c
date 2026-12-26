/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C4CA8 (src/levels/39_multiplayer_menu/L39_004C4B30.c, GPL-3.0), the same code in both games. */

typedef struct E_004C4CA8 E_004C4CA8;
struct E_004C4CA8 {
    E_004C4CA8 *f0;
    E_004C4CA8 *mac_context;
    E_004C4CA8 *cipher_context;
};
typedef struct {
    char _p0[0x68];
    E_004C4CA8 f68;
    E_004C4CA8 f74;
    void (*hmac_free)(void *);
} Type1;
extern void evp_cipher_ctx_free(void *);
/* Frees the read and write cipher contexts and compression state of the connection. */
void ssl_clear_cipher_contexts(Type1 *ssl) {
    E_004C4CA8 *contexts[2];
    s32 i;
    contexts[0] = &ssl->f68;
    contexts[1] = &ssl->f74;
    for (i = 0; i < 2; i++) {
        if (contexts[i]->cipher_context != 0) {
            evp_cipher_ctx_free(contexts[i]->cipher_context);
            contexts[i]->cipher_context = 0;
        }
        if (contexts[i]->mac_context != 0) {
            ssl->hmac_free(contexts[i]->mac_context);
            contexts[i]->mac_context = 0;
            contexts[i]->f0 = 0;
        }
    }
}
