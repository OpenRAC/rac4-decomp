#include "common.h"
#include "names/levels.h"

typedef struct { char _p[8]; s64 id; } SslCipherIdCompareView;

/* Compare two cipher pointers by ID. Return -1, zero or 1 for the sort
 * and lookup routines. */
s32 ssl_cipher_ptr_compare(SslCipherIdCompareView **left, SslCipherIdCompareView **right) {
    s64 difference = (*left)->id - (*right)->id;
    if (difference == 0) return 0;
    return difference > 0 ? 1 : -1;
}
