/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004F9278 (src/levels/39_multiplayer_menu/L39_004F8A78.c, GPL-3.0), the same code in both games. */

extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
/* Copies an ASN.1 object by encoding it with `i2d` and decoding the bytes with `d2i`. Returns
   the copy, or null when the source is null or out of memory. */
char *ASN1_dup(s32 (*i2d)(), char *(*d2i)(), char *object) {
    u8 *buffer, *cursor;
    long length;
    char *copy;
    if (object == 0) {
        return 0;
    }
    length = (long)i2d(object, 0);
    buffer = (u8 *)crypto_malloc((u32)length + 10);
    if (buffer == 0) {
        ERR_put_error(13, 106, 33, 0, 0);
        return 0;
    }
    cursor = buffer;
    length = i2d(object, &cursor);
    cursor = buffer;
    copy = d2i(0, &cursor, length);
    crypto_free(buffer);
    return copy;
}
