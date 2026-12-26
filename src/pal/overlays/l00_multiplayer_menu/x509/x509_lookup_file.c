/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern u8 D_L00_004A30A8[];

void *x509_lookup_file(void)
{
    return D_L00_004A30A8;
}
