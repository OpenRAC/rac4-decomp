/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;
extern s32 dnas_finish_decrypt(DmeTime *, u32 *);

/* Passes its arguments on to the end of a decryption and returns its status. */
s32 dnas_triple_decrypt_finish(DmeTime *start, u32 *out)
{
    return dnas_finish_decrypt(start, out);
}
