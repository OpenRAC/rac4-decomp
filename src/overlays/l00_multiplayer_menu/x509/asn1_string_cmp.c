/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Asn1String Asn1String;
typedef struct Type2 Type2;
struct Asn1String {
    s32 length;
    s32 type;
    s32 data;
};
struct Type2 {
    s32 length;
    s32 type;
    s32 data;
};

s32 libc_memcmp(s32, s32, s32);

/* Compares two ASN.1 strings by length, then bytes, then type. */
s32 ASN1_STRING_cmp(Asn1String *left, Type2 *right) {
    s32 length;
    s32 result;

    length = left->length;
    result = length - right->length;
    if (result == 0) {
        result = libc_memcmp(left->data, right->data, length);
        if (result == 0) {
            result = left->type - right->type;
        }
    }
    return result;
}
