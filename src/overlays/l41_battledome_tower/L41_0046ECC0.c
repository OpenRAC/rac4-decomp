/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/level_41.h"

extern void *selector6_interface_l41;

/* Returns the address of a 208-byte block and stores its size only for selector 6; otherwise
   returns 0. */
int func_L41_0046ECC0(int a1, int selector, u32 *out_size)
{
    if (selector != 6)
        return 0;
    *out_size = 208;
    return (unsigned int)&selector6_interface_l41;
}
