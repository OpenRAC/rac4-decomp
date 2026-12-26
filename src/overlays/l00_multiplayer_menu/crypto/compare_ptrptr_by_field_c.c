#include "common.h"
#include "names/levels.h"

// qsort-style comparison of two object pointers by +0xC.

typedef struct SortedRecord {
    char _p0[0xC];
    s32 fC;
} SortedRecord;

/* Sort comparison of two object pointers by the integer at offset 0xC. */
s32 compare_ptrptr_by_field_c(SortedRecord **left, SortedRecord **right) {
    return (*left)->fC - (*right)->fC;
}
