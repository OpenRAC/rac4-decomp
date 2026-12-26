/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef union {
    s32 i;
    void *p;
} HmacContext;

typedef struct {
    s32 pad[8];
    s32 (*get_digest)(void);
} CryptoMethodTable;

typedef struct {
    void *f0;
    CryptoMethodTable *method_table;
    s32 pad[5];
    HmacContext *context;
} CryptoOperation;

extern void hmac_ctx_free(HmacContext *);
extern HmacContext *hmac_ctx_new(void);

/* Replaces the operation's HMAC context and selects its digest method. Returns 0, 0x2715 if
   allocation fails or 0x2711 without a method. */
s32 crypto_create_digest(CryptoOperation *operation) {
    s32 ret;
    s32 digest;

    if (operation->context != 0) {
        hmac_ctx_free(operation->context);
        operation->context = 0;
    }
    operation->context = hmac_ctx_new();
    if (operation->context == 0) {
        ret = 0x2715;
    } else {
        digest = operation->method_table->get_digest();
        operation->context->i = digest;
        ret = (digest == 0) ? 0x2711 : 0;
    }
    return ret;
}
