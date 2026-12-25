/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"

extern void *D_00385F68;

/* For data id 12 stores 40 through the third argument and returns the address of the block at
   D_00385F68; returns 0 for any other id. */
int func_L41_00440F50(int a1, int data_id, u32 *size_out)
{
    if (data_id != 12)
        return 0;
    *size_out = 40;
    return (unsigned int)&D_00385F68;
}
