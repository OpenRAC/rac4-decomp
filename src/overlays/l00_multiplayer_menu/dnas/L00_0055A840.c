/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;
extern s32 dnas_finish_decrypt_mp(DmeTime *, u32 *);

/* Store milliseconds since start in out and return the timer status. */
s32 func_L00_0055A840(DmeTime *start, u32 *out)
{
    return dnas_finish_decrypt_mp(start, out);
}
