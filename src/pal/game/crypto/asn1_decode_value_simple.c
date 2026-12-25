/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_0050F538. */
extern s32 asn1_decode_item(s32, s32, s32, s32, s32, s32 *, s32, void **);
extern void lib_free(void *);

/* Decodes one ASN.1 value from a memory buffer with asn1_decode_item, frees the error path
   record, and on success stores the number of bytes used in output. Returns 0 or the decode
   error. */
s32 asn1_decode_value_simple(s32 items, s32 context, s32 data, s32 length, s32 *used_out, s32 slots)
{
    s32 used;
    void *error_path = NULL;
    s32 error;

    error = asn1_decode_item(items, context, data, length, 0, &used, slots, &error_path);
    if (error_path != NULL) {
        lib_free(error_path);
    }
    if (error != 0) {
        return error;
    }
    if (used_out != NULL) {
        *used_out = used;
    }
    return 0;
}
