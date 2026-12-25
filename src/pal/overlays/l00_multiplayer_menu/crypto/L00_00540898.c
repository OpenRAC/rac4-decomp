/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern void crypto_free(void *);

void func_L00_00540898(void *memory)
{
    crypto_free(memory);
}
