/* cflags: @ee29 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Dh Dh;
struct Dh {
    char _p0[0x4];
    s32 attributes;
    char _p8[0x4];
    s32 context;
};

extern char str_dh_meth_c[];
s32 crypto_add_lock(s32, s32, s32, s32, s32);
s32 crypto_free(void *);
s32 crypto_method_ctx_free(s32);
s32 crypto_attrs_free(s32);


/* Drops a reference to a DH object and, on the last one, frees its method context, attributes
   and itself. */
void dh_free(Dh *dh) {
    s32 context;
    s32 attributes;

    if (dh != NULL) {
        if (crypto_add_lock((char *)dh + 0x10, -1, 0x17, str_dh_meth_c, 0x70) <= 0) {
            context = dh->context;
            if (context != 0) {
                crypto_method_ctx_free(context);
            }
            attributes = dh->attributes;
            if (attributes != 0) {
                crypto_attrs_free(attributes);
            }
            crypto_free(dh);
        }
    }
}
