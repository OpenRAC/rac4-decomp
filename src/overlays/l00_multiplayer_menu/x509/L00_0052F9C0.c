/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc();
extern void *ASN1_STRING_type_new(s32 arg0);
extern s32 func_L00_005423D8(void);

// Allocate a 0xC-byte record: word 0 from func_L00_005423D8, word 1 from `ASN1_STRING_type_new`(3), word 2 cleared; report and return NULL on failure.
void *func_L00_0052F9C0(void) {
    s32 buf[12];
    s32 *temp_v0;
    s32 val;

    temp_v0 = crypto_malloc(0xC);
    if (temp_v0 == 0) {
        buf[11] = 0x42;
        ERR_put_error(0xD, 0xD7, 0x21, 0, 0);
        return 0;
    }
    val = func_L00_005423D8();
    temp_v0[0] = val;
    if (val == 0) {
        return 0;
    }
    val = (s32)ASN1_STRING_type_new(3);
    temp_v0[1] = val;
    if (val == 0) {
        return 0;
    }
    temp_v0[2] = 0;
    return temp_v0;
}
