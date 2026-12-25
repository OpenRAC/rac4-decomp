/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "pal/l41_descriptor_state.h"

extern s32 D_0021E714;
extern char D_00386050[];

/* Returns the address of a 20-byte block and stores its size, only for selector 0 while a hill
   moby exists and D_0021E714 is 1; otherwise returns 0. */
void *func_L41_00444998(s32 arg0, s32 selector, s32 *out_size)
{
    if (D_0021E714 != 1 || D_L41_00221A10 == NULL)
        return 0;
    if (selector == 0) {
        *out_size = 20;
        return D_00386050;
    }
    return 0;
}