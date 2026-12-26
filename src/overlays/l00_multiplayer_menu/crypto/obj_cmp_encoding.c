#include "common.h"
#include "names/core.h"
#include "names/levels.h"

// Compare two buffers by length (+0xC), then by content (+0x10) with `libc_memcmp`.

typedef struct AsnObject {
    char _p0[0xC];
    s32 length;
    s32 data;
} AsnObject;

extern s32 libc_memcmp(s32 arg0, s32 arg1, s32 arg2);

/* Compares two objects by encoding length, then by the encoded bytes. */
s32 obj_cmp_encoding(AsnObject *a, AsnObject *b) {
    s32 difference = a->length - b->length;

    if (difference != 0) {
        return difference;
    }
    return libc_memcmp(a->data, b->data, a->length);
}
