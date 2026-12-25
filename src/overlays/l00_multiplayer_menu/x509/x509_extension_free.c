/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 crypto_free(void *);                  /* extern */
s32 func_L00_00535898(s32);                     /* extern */
s32 ASN1_STRING_free(s32);                     /* extern */

/* Frees a certificate extension: calls its free callback at +0x1C when the data at +0x18 is set,
   then frees the object id, the value and the struct. */
void X509_EXTENSION_free(void *extension) {
    s32 (*free_callback)();

    if (extension != NULL) {
        if ((*(s32 *)((u8 *)(extension) + 0x18)) != 0) {
            free_callback = (*(s32 (**)())((u8 *)(extension) + 0x1C));
            if (free_callback != NULL) {
                free_callback();
            }
        }
        func_L00_00535898((*(s32 *)((u8 *)(extension) + 0)));
        ASN1_STRING_free((*(s32 *)((u8 *)(extension) + 8)));
        crypto_free(extension);
    }
}
