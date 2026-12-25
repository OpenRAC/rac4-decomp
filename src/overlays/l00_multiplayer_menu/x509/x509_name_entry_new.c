/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Allocates a 0x14-byte record, clears it, stores a call's result in it and returns it; NULL on failure. */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);
extern s32 ASN1_OCTET_STRING_new(void);

/* Allocates an empty name entry with a new value string. Returns it, or null when out of memory. */
void *X509_NAME_ENTRY_new(void) {
    s32 err[12];
    s32 *entry;
    s32 value;

    entry = crypto_malloc(0x14);
    if (entry == 0) {
        err[11] = 0xEE;
        goto fail;
    }
    entry[0] = 0;
    entry[1] = 0;
    entry[3] = 0;
    value = ASN1_OCTET_STRING_new();
    entry[2] = value;
    return (value != 0) ? entry : 0;
fail:
    ERR_put_error(0xD, 0xD3, 0x21, 0, 0);
    return 0;
}
