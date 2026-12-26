/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;
extern s32 dnas_decrypt_update(DmeTime *, u32 *);

/* Store milliseconds since start in out and return the timer status. */
s32 dnas_triple_decrypt_update(DmeTime *start, u32 *out)
{
    return dnas_decrypt_update(start, out);
}
