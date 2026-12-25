/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad[0x28];
} Type1;

extern Type1 D_004990D0[];

/* Return the table record for an index below 0x23, counted from the end. */
Type1 *func_L00_004FE270(u32 index)
{
    if (index < 0x23)
        return &D_004990D0[0x22 - index];
    return 0;
}
