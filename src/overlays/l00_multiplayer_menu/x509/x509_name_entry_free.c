/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 crypto_free(void *);                  /* extern */
s32 ASN1_STRING_free(s32);                     /* extern */
s32 func_L00_00535898(s32);                     /* extern */

/* Frees a name entry: its object id, its value string and the struct; null is ignored. */
void X509_NAME_ENTRY_free(void *entry) {
    if (entry != NULL) {
        func_L00_00535898((*(s32 *)((u8 *)(entry) + 4)));
        ASN1_STRING_free((*(s32 *)((u8 *)(entry) + 8)));
        crypto_free(entry);
    }
}
