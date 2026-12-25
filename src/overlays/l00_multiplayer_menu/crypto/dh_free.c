/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

typedef struct S_arg0 S_arg0;
struct S_arg0 {
    char _p0[0x4];
    s32 attributes;
    char _p8[0x4];
    s32 context;
};

extern char D_004AD1F0[];
s32 func_L00_004FAAF0(s32, s32, s32, s32, s32);
s32 crypto_free(void *);
s32 crypto_method_ctx_free(s32);
s32 crypto_attrs_free(s32);


/* Drops a reference to a DH object and, on the last one, frees its method context, attributes
   and itself. */
void dh_free(S_arg0 *dh) {
    s32 context;
    s32 attributes;

    if (dh != NULL) {
        if (func_L00_004FAAF0((char *)dh + 0x10, -1, 0x17, D_004AD1F0, 0x70) <= 0) {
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
