/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc();
extern void *ASN1_STRING_type_new(s32 arg0);
extern s32 func_L00_005423D8(void);

// Allocate an 8-byte record and fill both fields; return NULL (and free nothing) on any failure.
void *func_L00_0052FE48(void) {
    s32 *p = (s32 *)crypto_malloc(8);
    s32 temp;
    s32 buf[12];

    if (p == 0) {
        buf[11] = 0x37;
        ERR_put_error(0xD, 0xDB, 0x21, 0, 0);
        return 0;
    }
    p[0] = func_L00_005423D8();
    if (p[0] == 0) {
        return 0;
    }
    temp = (s32)ASN1_STRING_type_new(4);
    p[1] = temp;
    return (temp == 0) ? 0 : p;
}
