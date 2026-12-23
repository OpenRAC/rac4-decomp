/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;
extern s32 func_L00_005579D0(DmeTime *, u32 *);

/* Store milliseconds since start in out and return the timer status. */
s32 func_L00_005545E0(DmeTime *start, u32 *out)
{
    return func_L00_005579D0(start, out);
}
