/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef union {
    s32 i;
    void *p;
} CipherContext;
extern s32 evp_cipher_ctx_reset(CipherContext *);
extern CipherContext *evp_cipher_ctx_new(void);
extern void evp_cipher_ctx_free(CipherContext *);
typedef struct {
    s32 pad[8];
    s32 (*get_cipher)(void);
} CryptoMethodTable;
typedef struct {
    void *f0;
    CryptoMethodTable *method_table;
    s32 pad[5];
    CipherContext *context;
} CryptoOperation;
/* Replaces the operation's cipher context and binds its method. Returns 0, 0x2715 if allocation
   fails or 0x2711 if setup fails. */
s32 crypto_create_cipher(CryptoOperation *operation) {
    s32 cipher;
    if (operation->context != 0) {
        evp_cipher_ctx_free(operation->context);
        operation->context = 0;
    }
    operation->context = evp_cipher_ctx_new();
    if (operation->context == 0) return 0x2715;
    cipher = operation->method_table->get_cipher();
    operation->context->i = cipher;
    if (cipher == 0) return 0x2711;
    return evp_cipher_ctx_reset(operation->context) != 0 ? 0 : 0x2711;
}
