/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Returns the encoded size of an object from its constructed flag, content length and tag. */
s32 ASN1_object_size(s32 constructed, s32 length, s32 tag) {
    s32 size;
    s32 t0;

    size = length + 1;
    if (tag >= 0x1F) {
        while (tag > 0) {
            tag >>= 7;
            size++;
        }
    }
    t0 = length < 0x80;
    if (length == 0) {
        size = ((constructed ^ 2) == 0) ? (size + 2) : size;
    }
    size++;
    if (!t0 && length > 0) {
        while (length > 0) {
            length >>= 8;
            size++;
        }
    }
    return size;
}
