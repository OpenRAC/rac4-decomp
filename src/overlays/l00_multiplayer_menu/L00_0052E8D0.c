/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct { int f0; } T0;
typedef struct { int f0; T0 *f4; } T1;

/* Returns the first field of the certificate info record of a certificate (its version value), or
 * 0 for a null certificate. Parameter a is the certificate. */
int func_L00_0052E8D0(T1 *a) {
    if (a == 0) return 0;
    return a->f4->f0;
}
