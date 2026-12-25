/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void *crypto_malloc(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Allocates an empty string object of the given ASN.1 type. Returns it, or null after reporting
   out of memory. */
void *ASN1_STRING_type_new(s32 type) {
    u8 *string = crypto_malloc(0x18);
    if (string == 0) {
        ERR_put_error(0xD, 0x74, 0x21, 0, 0);
        return 0;
    }
    *(s32 *)(string + 4) = type;
    *(s32 *)string = 0;
    *(s32 *)(string + 8) = 0;
    *(u64 *)(string + 0x10) = 0;
    return string;
}
