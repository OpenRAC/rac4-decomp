/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 crypto_free(void *);                  /* extern */
s32 ASN1_STRING_free(s32);                     /* extern */
s32 ASN1_STRING_free(s32);                     /* extern */

/* Frees a record of two strings and the struct; a null pointer is ignored. */
void func_L00_00530210(void *validity) {
    if (validity != NULL) {
        ASN1_STRING_free((*(s32 *)((u8 *)(validity) + 0)));
        ASN1_STRING_free((*(s32 *)((u8 *)(validity) + 4)));
        crypto_free(validity);
    }
}
