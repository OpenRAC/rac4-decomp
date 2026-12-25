/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
};
struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
};

s32 func_0011A2DC(s32, s32, s32);

/* Compares two ASN.1 strings by length, then bytes, then type. */
s32 ASN1_STRING_cmp(Type1 *left, Type2 *right) {
    s32 length;
    s32 result;

    length = left->f0;
    result = length - right->f0;
    if (result == 0) {
        result = func_0011A2DC(left->f8, right->f8, length);
        if (result == 0) {
            result = left->f4 - right->f4;
        }
    }
    return result;
}
