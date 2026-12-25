/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef union {
    s32 i;
    void *p;
} Type3;
extern s32 func_L00_0051A258(Type3 *);
extern Type3 *evp_cipher_ctx_new(void);
extern void evp_cipher_ctx_free(Type3 *);
typedef struct {
    s32 pad[8];
    s32 (*f20)(void);
} Type2;
typedef struct {
    void *f0;
    Type2 *method_table;
    s32 pad[5];
    Type3 *context;
} Type1;
/* Replaces the operation's cipher context and binds its method. Returns 0, 0x2715 if allocation
   fails or 0x2711 if setup fails. */
s32 crypto_create_cipher(Type1 *operation) {
    s32 cipher;
    if (operation->context != 0) {
        evp_cipher_ctx_free(operation->context);
        operation->context = 0;
    }
    operation->context = evp_cipher_ctx_new();
    if (operation->context == 0) return 0x2715;
    cipher = operation->method_table->f20();
    operation->context->i = cipher;
    if (cipher == 0) return 0x2711;
    return func_L00_0051A258(operation->context) != 0 ? 0 : 0x2711;
}
