/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 crypto_free(void *);                  /* extern */
s32 ASN1_STRING_free(s32);                     /* extern */
s32 x509_algor_free(s32);                     /* extern */

/* Frees a signature-style record: its algorithm, its digest string and the struct. */
void X509_SIG_free(void *sig) {
    if (sig != NULL) {
        x509_algor_free((*(s32 *)((u8 *)(sig) + 0)));
        ASN1_STRING_free((*(s32 *)((u8 *)(sig) + 4)));
        crypto_free(sig);
    }
}
