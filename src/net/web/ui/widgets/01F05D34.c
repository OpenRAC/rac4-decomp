/* cflags: @ee296 -Os -G0 -fno-schedule-insns */
#include "common.h"

extern u32 D_0016E3A8[];
/* Clears a cell record and gives it the next running id. */
u32 func_01F05D34(void *unused, u32 *record)
{
    u32 next = D_0016E3A8[0], old;
    record[0]=0;
    old = next++;
    record[1]=0; record[2]=0; record[3]=0; record[4]=0; record[5]=0;
    D_0016E3A8[0] = next;
    record[6] = old;
    return next;
}
