/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern u8 D_004A1CB8;

/* Stores the address of a constant table in `table_out` and returns 0. */
s32 func_L00_00530BA0(void **table_out)
{
    *table_out = &D_004A1CB8;
    return 0;
}
