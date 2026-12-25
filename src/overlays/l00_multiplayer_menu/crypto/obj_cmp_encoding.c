#include "common.h"
#include "names/levels.h"

// Compare two buffers by length (+0xC), then by content (+0x10) with func_0011A2DC.

typedef struct Type1 {
    char _p0[0xC];
    s32 length;
    s32 data;
} Type1;

extern s32 func_0011A2DC(s32 arg0, s32 arg1, s32 arg2);

/* Compares two objects by encoding length, then by the encoded bytes. */
s32 obj_cmp_encoding(Type1 *a, Type1 *b) {
    s32 difference = a->length - b->length;

    if (difference != 0) {
        return difference;
    }
    return func_0011A2DC(a->data, b->data, a->length);
}
