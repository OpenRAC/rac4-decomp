/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;
extern s32 dnas_encrypt_blocks(DmeTime *, u32 *);

/* Store milliseconds since start in out and return the timer status. */
s32 dnas_update_triple_encrypt(DmeTime *start, u32 *out)
{
    return dnas_encrypt_blocks(start, out);
}
