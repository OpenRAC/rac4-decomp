#include "common.h"
#include "names/levels.h"

// qsort-style comparison of two object pointers by +0xC.

typedef struct Type2 {
    char _p0[0xC];
    s32 fC;
} Type2;

/* Sort comparison of two object pointers by the integer at offset 0xC. */
s32 compare_ptrptr_by_field_c(Type2 **left, Type2 **right) {
    return (*left)->fC - (*right)->fC;
}
