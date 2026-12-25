/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc();
extern void *ASN1_STRING_type_new(s32 arg0);

// Allocate an 8-byte record: word 0 and word 1 from `ASN1_STRING_type_new`(0x17); report and return NULL on failure, NULL when either word is zero.
void *func_L00_00530190(void) {
    s32 buf[12];
    s32 *temp_v0;
    s32 val;

    temp_v0 = crypto_malloc(8);
    if (temp_v0 == 0) {
        buf[11] = 0x37;
        ERR_put_error(0xD, 0xDD, 0x21, 0, 0);
        return 0;
    }
    val = (s32)ASN1_STRING_type_new(0x17);
    temp_v0[0] = val;
    if (val == 0) {
        return 0;
    }
    val = (s32)ASN1_STRING_type_new(0x17);
    temp_v0[1] = val;
    return (val == 0) ? 0 : temp_v0;
}
