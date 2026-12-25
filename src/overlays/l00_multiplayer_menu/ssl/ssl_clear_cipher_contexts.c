/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C4CA8 (src/levels/39_multiplayer_menu/L39_004C4B30.c, GPL-3.0), the same code in both games. */

typedef struct E_004C4CA8 E_004C4CA8;
struct E_004C4CA8 {
    E_004C4CA8 *f0;
    E_004C4CA8 *f4;
    E_004C4CA8 *f8;
};
typedef struct {
    char _p0[0x68];
    E_004C4CA8 f68;
    E_004C4CA8 f74;
    void (*f80)(void *);
} Type1;
extern void evp_cipher_ctx_free(void *);
/* Frees the read and write cipher contexts and compression state of the connection. */
void ssl_clear_cipher_contexts(Type1 *ssl) {
    E_004C4CA8 *contexts[2];
    s32 i;
    contexts[0] = &ssl->f68;
    contexts[1] = &ssl->f74;
    for (i = 0; i < 2; i++) {
        if (contexts[i]->f8 != 0) {
            evp_cipher_ctx_free(contexts[i]->f8);
            contexts[i]->f8 = 0;
        }
        if (contexts[i]->f4 != 0) {
            ssl->f80(contexts[i]->f4);
            contexts[i]->f4 = 0;
            contexts[i]->f0 = 0;
        }
    }
}
